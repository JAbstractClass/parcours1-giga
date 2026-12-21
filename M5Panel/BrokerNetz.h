// Netzwerkteil fuer den MQTT-Broker, der nie wartet.
// Der Broker (PicoMQTT) bedient alle Geraete nacheinander in einer Schleife. Mit dem normalen WiFiClient
// haelt ein einziges haengendes Geraet (z. B. ein zugeklappter Mac) alle anderen an: beim Senden bis 10 s,
// bei halb angekommenen Paketen und beim Anmelden bis 5 s. So lange kam kein Lebenszeichen zum Giga, und
// der stoppt nach 5 s die Anlage. Hier gilt stattdessen:
//   - Senden geht in einen Puffer und wird gesammelt verschickt (statt in vielen 128-Byte-Paketen)
//   - Gelesen wird erst, wenn eine MQTT-Nachricht ganz da ist
//   - Wer 3 s nichts abnimmt oder dessen Puffer ueberlaeuft, wird getrennt - nur dieses eine Geraet
#pragma once
#include <PicoMQTT.h>
#include <lwip/sockets.h>
#include <errno.h>
#include <string>
#include <vector>

class NetzClient : public Client {
  static const size_t TX_MAX = 8192, RX_MAX = 4096;
  int fd; std::string tx, rx; size_t pos = 0, frei = 0; unsigned long fortschritt = 0; bool zu = false;
  static bool spaeter() { return errno == EAGAIN || errno == EWOULDBLOCK || errno == ENOMEM; }
  void holen() {
    char b[512];
    while (fd >= 0 && !zu && rx.size() - pos < RX_MAX) {
      int n = lwip_recv(fd, b, sizeof(b), MSG_DONTWAIT);
      if (n > 0) { if (pos) { rx.erase(0, pos); pos = 0; } rx.append(b, n); }
      else { if (n == 0 || !spaeter()) zu = true; break; }
    }
  }
  // Laenge der vordersten Nachricht, 0 = noch nicht ganz da
  size_t ganze() {
    size_t da = rx.size() - pos, len = 0;
    for (size_t i = 1; i <= 4 && i < da; i++) {
      uint8_t c = rx[pos + i]; len |= (size_t)(c & 127) << (7 * (i - 1));
      if (!(c & 128)) { len += i + 1; if (len > RX_MAX) { stop(); return 0; } return da >= len ? len : 0; }
    }
    if (da >= 5) stop();   // kein gueltiges MQTT
    return 0;
  }
public:
  unsigned long seit = millis();
  explicit NetzClient(int f) : fd(f) {}
  ~NetzClient() { stop(); }
  NetzClient(const NetzClient&) = delete;
  void pumpen() {
    if (fd < 0 || tx.empty()) return;
    int n = lwip_send(fd, tx.data(), tx.size(), MSG_DONTWAIT);
    if (n > 0) { tx.erase(0, n); fortschritt = millis(); }
    else if (!spaeter() || millis() - fortschritt > 3000) stop();
  }
  int connect(IPAddress, uint16_t) override { return 0; }
  int connect(const char*, uint16_t) override { return 0; }
  size_t write(uint8_t b) override { return write(&b, 1); }
  size_t write(const uint8_t* d, size_t n) override {
    if (fd < 0) return 0;
    if (tx.size() + n > TX_MAX) { pumpen(); if (fd < 0) return 0; if (tx.size() + n > TX_MAX) { stop(); return 0; } }
    if (tx.empty()) fortschritt = millis();
    tx.append((const char*)d, n);
    return n;
  }
  int available() override {
    if (frei) return frei;
    pumpen(); holen();
    return frei = ganze();
  }
  int read() override { uint8_t b; return read(&b, 1) == 1 ? b : -1; }
  int read(uint8_t* b, size_t n) override {
    if (!available()) return -1;
    n = std::min(n, frei); memcpy(b, rx.data() + pos, n); pos += n; frei -= n;
    if (pos == rx.size()) { rx.clear(); pos = 0; }
    return n;
  }
  int peek() override { return available() ? (uint8_t)rx[pos] : -1; }
  void flush() override { pumpen(); }
  void stop() override {
    if (fd < 0) return;
    if (!tx.empty()) lwip_send(fd, tx.data(), tx.size(), MSG_DONTWAIT);
    lwip_close(fd); fd = -1; tx.clear(); rx.clear(); pos = frei = 0;
  }
  uint8_t connected() override { return fd >= 0 && (!zu || frei); }
  operator bool() override { return connected(); }
};

class NetzServer : public PicoMQTT::ServerSocketInterface {
  uint16_t port; int fd = -1; std::vector<NetzClient*> neu;
public:
  explicit NetzServer(uint16_t p) : port(p) {}
  void begin() override {
    fd = lwip_socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return;
    int an = 1; lwip_setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &an, sizeof(an));
    sockaddr_in a = {}; a.sin_family = AF_INET; a.sin_port = htons(port); a.sin_addr.s_addr = INADDR_ANY;
    if (lwip_bind(fd, (sockaddr*)&a, sizeof(a)) < 0 || lwip_listen(fd, 4) < 0) { lwip_close(fd); fd = -1; return; }
    lwip_fcntl(fd, F_SETFL, O_NONBLOCK);
  }
  // Neue Geraete warten hier, bis ihre Anmeldung ganz da ist (hoechstens 5 s) - der Broker laeuft weiter
  Client* accept_client() override {
    if (fd < 0) { static unsigned long t = 0; if (millis() - t > 1000) { t = millis(); begin(); } return nullptr; }
    int c = lwip_accept(fd, nullptr, nullptr);
    if (c >= 0) {
      int an = 1; lwip_setsockopt(c, IPPROTO_TCP, TCP_NODELAY, &an, sizeof(an)); lwip_setsockopt(c, SOL_SOCKET, SO_KEEPALIVE, &an, sizeof(an));
      if (neu.size() < 4) neu.push_back(new NetzClient(c)); else lwip_close(c);
    }
    for (size_t i = 0; i < neu.size(); i++) {
      NetzClient* n = neu[i];
      if (n->available()) { neu.erase(neu.begin() + i); return n; }
      if (!n->connected() || millis() - n->seit > 5000) { delete n; neu.erase(neu.begin() + i); i--; }
    }
    return nullptr;
  }
};

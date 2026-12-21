// ---------- MQTT: Verbindung zum M5Stack-Bedienpanel ----------
// Das M5Stack ist der MQTT-Broker (PicoMQTT, Port 1883) und meldet sich per UDP-Broadcast
// ("P1BROKER" an Port 47900). Der Giga verbindet sich als Client - ganz ohne Internet.
// (Dateiname beginnt mit "Web", damit Arduino sie nach Web.ino einfuegt.)
//
// Themen:
//   p1/status   Giga -> M5   Zustand als JSON (wie /status), 4x pro Sekunde
//   p1/einst    Giga -> M5   alle Einstellungen als JSON (wie /einst), nach jeder Aenderung
//   p1/cmd      M5 -> Giga   ein Befehlsbuchstabe (a w h s l x v j k z q)
//   p1/set      M5 -> Giga   "schluessel=wert", z. B. "weiche_ms=800"
//   p1/lampe    M5 -> Giga   Testfarbe der Statuslampe (a g o r b w 0)
//   p1/get      M5 -> Giga   Einstellungen neu senden
//   p1/hb       M5 -> Giga   Lebenszeichen alle 500 ms. Bleibt es aus, geht die Anlage in den sicheren Zustand.
#include <ArduinoMqttClient.h>

// Verbindung zum M5 mit eigenem Sendepuffer. Das normale write() wartet bis zu 1,5 s, wenn der kleine
// Netzwerkpuffer des Giga (1072 Byte) noch nicht bestaetigt ist - so lange stand frueher die ganze
// Hauptschleife (Webseite "nicht erreichbar", Servo, Sensor). Hier wird nie gewartet: was nicht
// hineinpasst, bleibt im Puffer und geht beim naechsten Durchlauf raus.
class PufferNetz : public WiFiClient {
  uint8_t puf[3072]; size_t voll = 0; unsigned long fortschritt = 0;
public:
  using Print::write;
  bool leer() { return voll == 0; }
  bool platz(size_t n) { return voll + n <= sizeof(puf); }
  void pumpen() {
    if (!voll) return;
    Socket* s = client ? client->getSocket() : nullptr;
    if (!s) { voll = 0; return; }
    int n = s->send(puf, voll);                       // Socket ist nicht blockierend
    if (n > 0) { voll -= n; memmove(puf, puf + n, voll); fortschritt = millis(); }
    else if (millis() - fortschritt > 2000) stop();   // 2 s nichts losgeworden: neu verbinden, bevor der M5-Waechter (5 s) die Anlage stoppt
  }
  int connect(IPAddress ip, uint16_t port) override { voll = 0; return WiFiClient::connect(ip, port); }
  int connect(const char* host, uint16_t port) override { voll = 0; return WiFiClient::connect(host, port); }
  void stop() override { voll = 0; WiFiClient::stop(); }
  size_t write(uint8_t b) override { return write(&b, 1); }
  size_t write(const uint8_t* d, size_t n) override {
    if (!platz(n)) pumpen();
    if (!platz(n)) return 0;
    if (!voll) fortschritt = millis();
    memcpy(puf + voll, d, n); voll += n;
    pumpen();
    return n;
  }
  int available() override { pumpen(); return WiFiClient::available(); }
};
PufferNetz mqttNetz;
MqttClient mqtt(mqttNetz);
WiFiUDP suchUdp;
const int SUCH_PORT = 47900;
const unsigned long M5_TIMEOUT_MS = 5000;   // so lange ohne Lebenszeichen -> sicherer Zustand
IPAddress brokerIp;
bool brokerBekannt = false;
unsigned long brokerGesehen = 0, mqttVersuch = 0, mqttPause = 0, statusT = 0, m5Hb = 0;
bool m5Aktiv = false;           // M5 hat sich gemeldet -> Waechter scharf
bool udpAn = false;             // Suche nach dem M5 laeuft (belegt einen der wenigen Sockets des Giga)

String m5Status() {
  return String("\"") + (m5Aktiv ? "ok" : m5Verloren ? "verloren" : mqtt.connected() ? "warte" : brokerBekannt ? "getrennt" : "aus") + "\"";
}

// Audio-Paket (binaer) ans M5. Ohne Verbindung wird es verworfen.
void audioSenden(const char* thema, const uint8_t* daten, size_t n) {
  if (!mqtt.connected()) return;
  mqtt.beginMessage(thema, (unsigned long)n);
  mqtt.write(daten, n);
  mqtt.endMessage();
}

// false = gerade kein Platz im Puffer, spaeter nochmal versuchen
bool mqttSenden(const char* thema, const String& text) {
  if (!mqtt.connected()) return true;
  if (!mqttNetz.platz(text.length() + strlen(thema) + 16)) return false;
  mqtt.beginMessage(thema, (unsigned long)text.length());
  mqtt.print(text);
  mqtt.endMessage();
  return true;
}

void mqttNachricht(int groesse) {
  netzT = millis();
  String thema = mqtt.messageTopic();
  String text;
  while (mqtt.available()) text += (char)mqtt.read();
  if (thema == "p1/hb") {
    m5Hb = millis(); m5Rssi = text.toInt();   // Inhalt des Lebenszeichens: WLAN-Staerke des M5
    m5Ton = text.indexOf(";t") > 0;             // ";t" dahinter: M5 spielt das Lied selbst ab
    if (!m5Aktiv) { m5Aktiv = true; Serial.println("M5Stack verbunden"); einstSenden = true; }
    return;
  }
  if (thema == "p1/claude/ok") { claudeOk = text; return; }   // "<job>:ja" oder "<job>:nein", in der Hauptschleife gesendet
  if (thema == "p1/token") { if (text.length() >= 24 && text.length() < 100) p1Token = text; return; }
  if (thema == "p1/cmd" || thema == "p1/set") bedient();
  if (thema == "p1/cmd" && text.length() == 1 && strchr("awhslxvjkzq", text[0])) { befehl(text[0]); statusT = 0; }
  else if (thema == "p1/set") {
    int e = text.indexOf('=');
    // "aufzug=0/1": Aufzug gezielt aus/an (nicht umschalten), damit Claudes Befehle sicher wirken
    if (e > 0 && text.substring(0, e) == "aufzug") { setAufzug(text.substring(e + 1).toInt() != 0); statusT = 0; return; }
    // "quittieren=1": alle Stoerungen quittieren (fuer Claude, ohne neue M5-Firmware)
    if (e > 0 && text.substring(0, e) == "quittieren") { quittieren(); statusT = 0; return; }
    // "weiche1=1/2", "weiche2=1/2": Weiche gezielt stellen (faehrt immer, auch wenn sie dort schon stehen soll)
    if (e > 0 && text.substring(0, e) == "weiche1") { bedient(); stellen(weiche, text.substring(e + 1).toInt() != 2); statusT = 0; return; }
    if (e > 0 && text.substring(0, e) == "weiche2") { bedient(); stellen(hebel, text.substring(e + 1).toInt() != 2); statusT = 0; return; }
    if (e > 0 && einstSetzen(text.substring(0, e), text.substring(e + 1).toInt())) { einstAnwenden(); einstSpeichern(); }
    einstSenden = true;
  }
  else if (thema == "p1/lampe" && text.length() == 1 && strchr("agorbw0", text[0])) { lampeModus = text[0]; statusT = 0; }
  else if (thema == "p1/get") einstSenden = true;
}

void mqttSetup() {
  if (!wlanOk) return;
  udpAn = suchUdp.begin(SUCH_PORT);
  mqtt.setId("giga-parcours1");
  mqtt.setKeepAliveInterval(60000);   // eigene Pausen (z. B. GitHub-Abfrage) duerfen die Verbindung nicht kappen
  mqtt.setConnectionTimeout(1500);
  mqtt.setTxPayloadSize(1100);
  mqtt.onMessage(mqttNachricht);
}

// Waechter: das M5 war verbunden und meldet sich nicht mehr -> alles stoppen
void m5Waechter() {
  if (!m5Aktiv || millis() - m5Hb < M5_TIMEOUT_MS) return;
  m5Aktiv = false;
  if (M5_WAECHTER && (aufzugAn || stoppOffen || weiche.aktiv || hebel.aktiv)) {   // steht alles, ist nichts zu sichern: kein Alarm
    motorenStopp();   // Weihnachtsmodus laeuft weiter, die Musik kommt dann von der Anlage
    m5Verloren = true;
    Serial.println("STOERUNG: Verbindung zum M5Stack verloren -> sicherer Zustand (alles aus)");
  } else Serial.println("M5Stack getrennt");
}

void mqttLoop() {
  if (!wlanOk) { m5Waechter(); return; }   // ohne WLAN fehlt auch das Lebenszeichen: Waechter bleibt scharf
  // War der Giga selbst blockiert (HTTPS-Abfrage, Update), ist das kein Ausfall des M5:
  // Lebenszeichen-Uhr dann neu starten, damit der Waechter nicht faelschlich ausloest.
  static unsigned long letzterLauf = 0;
  if (millis() - letzterLauf > 400) m5Hb = millis();
  letzterLauf = millis();
  // Der Giga hat nur wenige Netzwerk-Sockets (Webserver, Webclient, GitHub, MQTT).
  // Die UDP-Suche deshalb nur offen halten, solange keine MQTT-Verbindung besteht.
  if (mqtt.connected() && udpAn) { suchUdp.stop(); udpAn = false; }
  if (!mqtt.connected() && !udpAn) { udpAn = suchUdp.begin(SUCH_PORT); }
  // Broker suchen bzw. Adresse aktuell halten
  int n = udpAn ? suchUdp.parsePacket() : 0;
  if (n > 0) {
    netzT = millis();
    char b[32]; int l = suchUdp.read(b, sizeof(b) - 1); b[max(0, l)] = 0;
    if (strncmp(b, "P1BROKER", 8) == 0) {
      IPAddress ip = suchUdp.remoteIP();
      if (!brokerBekannt || ip != brokerIp) { brokerIp = ip; mqttPause = 0; Serial.print("M5Stack-Broker gefunden: "); Serial.println(ip); }
      brokerBekannt = true; brokerGesehen = millis();
    }
  }
  unsigned long tp = millis();
  if (mqtt.connected()) mqtt.poll();   // vor dem Waechter: ein wartendes Lebenszeichen zaehlt noch
  dPollA = max(dPollA, millis() - tp);
  if (millis() - dMT > 3000) { dMT = millis(); dPoll = dPollA; dSend = dSendA; dConn = dConnA; dPollA = dSendA = dConnA = 0; }
  m5Waechter();
  if (!brokerBekannt) return;

  if (!mqtt.connected()) {
    // Nur verbinden, wenn das M5 sich gerade per UDP meldet: ein Verbindungsversuch zu einem
    // ausgeschalteten M5 blockiert den Giga sonst viele Sekunden (Webseite, Sensor, Servo).
    if (millis() - brokerGesehen > 2500) return;
    if (millis() - mqttVersuch < mqttPause) return;
    mqttVersuch = millis();
    unsigned long tc = millis();
    bool okc = mqtt.connect(brokerIp, 1883);
    dConnA = max(dConnA, millis() - tc); verbindungen++;
    if (okc) {
      mqtt.subscribe("p1/cmd"); mqtt.subscribe("p1/set"); mqtt.subscribe("p1/lampe");
      mqtt.subscribe("p1/get"); mqtt.subscribe("p1/hb"); mqtt.subscribe("p1/token"); mqtt.subscribe("p1/claude/ok");
      mqttPause = 2000; einstSenden = true;
      Serial.println("MQTT verbunden");
    } else {
      mqttPause = min(20000UL, mqttPause * 2 + 2000);   // nicht dauernd blockieren, wenn das M5 aus ist
      if (millis() - brokerGesehen > 10000) brokerBekannt = false;
    }
    return;
  }
  mqttNetz.pumpen();
  if (einstSenden && mqttSenden("p1/einst", einstJson())) einstSenden = false;
  // haengt noch Altes im Puffer, diesen Status auslassen: der naechste ist ohnehin frischer
  if (millis() - statusT >= 250 && mqttNetz.leer()) { statusT = millis(); unsigned long ts = millis(); mqttSenden("p1/status", statusJson()); dSendA = max(dSendA, millis() - ts); }
}

// ---------- WLAN, Weboberflaeche, OTA-Update ----------
//
// WLAN laut arduino_secrets.h: vorhandenes Netz (z. B. Hotspot) oder eigenes Netz "Parcours1"
// (http://192.168.3.1). Klappt das vorhandene Netz nicht, startet automatisch das eigene.
// Die Adresse steht beim Start im seriellen Monitor und mit '?'.
// Seiten:
//   /            Bedienoberflaeche (mehrere Geraete gleichzeitig moeglich)
//   /status      Zustand als JSON
//   /cmd?c=X     Befehl ausfuehren (gleiche Buchstaben wie im seriellen Monitor)
//   /update?url= Firmware per WLAN laden (.ota-Datei, z. B. von ./ota.sh bereitgestellt)

#include <WiFi.h>
#include <WiFiUdp.h>
#include <Arduino_Portenta_OTA.h>
#include "arduino_secrets.h"
#include "Zertifikate.h"
#include "utility/https_request.h"

// version.h wird von GitHub Actions (bzw. ./flash.sh) erzeugt: FW_COMMIT + OTA_BASIS
#if __has_include("version.h")
#include "version.h"
#endif
#ifndef FW_COMMIT
#define FW_COMMIT "lokal"     // lokal gebaut -> kein automatisches Update
#endif
#ifndef OTA_BASIS
#define OTA_BASIS "https://jabstractclass.github.io/parcours1-giga"
#endif

const char FW_VERSION[] = FW_COMMIT;
const char FW_DATUM[]   = __DATE__ " " __TIME__;
const int  OTA_PORT = 8000;   // Port, auf dem ./ota.sh die .ota-Datei anbietet
const unsigned long UPDATE_PRUEF_MS = 60000;   // so oft auf GitHub nach neuer Version schauen

WiFiServer server(80);
bool wlanOk = false;
// fuer das Wiederverbinden (WebWlan.ino)
bool wlanNotnetz = false, wlanSichtbar = false;   // eigenes Notfall-WLAN aktiv / Hotspot war beim Start zu sehen
volatile unsigned long netzT = 0;                 // zuletzt etwas aus dem Netz empfangen
uint32_t wlanNeu = 0;                             // so oft neu verbunden
String otaUrl = "";           // gesetzt -> Update wird im naechsten loop ausgefuehrt
String otaMeldung = "";
// OTA-Speicher nur EINMAL einbinden: ein zweites begin() schlaegt mit Fehler -3 fehl
Arduino_Portenta_OTA_QSPI* otaObj = nullptr;
bool otaBereit = false;
// Datenverbrauch des Giga (Nutzdaten der Antworten + Anzahl Abrufe)
uint32_t datenBytes = 0, datenAbrufe = 0;
mbed::Callback<void(const char*, uint32_t)> abrufZiel;
String neuesteVersion = "";   // zuletzt auf GitHub gesehener Commit
unsigned long letztePruefung = 0;
bool erstePruefung = true;
// Die GitHub-Abfrage laeuft in einem eigenen Thread: der HTTPS-Aufbau dauert Sekunden und
// hielt frueher einmal pro Minute die ganze Anlage und die Webseite an.
volatile bool ghStart = false, ghLaeuft = false, ghFertig = false;
String ghVersion = "";
// Auto-Update nie mitten im Betrieb: erst wenn UPD_RUHE_MS lang nichts lief und nichts bedient wurde,
// dann UPD_COUNTDOWN_MS Countdown (jede Bedienung bricht ihn ab). updRest steht im Status als "upd":
// 0 = kein Update, -1 = bereit, wartet auf Ruhe, >0 = startet in so vielen Sekunden.
const unsigned long UPD_RUHE_MS = 30000, UPD_COUNTDOWN_MS = 20000;
String updBereit = "";
int updRest = 0;
unsigned long aktivT = 0;             // letzte Bewegung oder Bedienung
void bedient() { aktivT = millis(); }
rtos::Thread ghThread(osPriorityNormal, 24 * 1024, nullptr, "github");
bool internetOk = false;      // letzter Abruf von GitHub hat geklappt
char lampeModus = 'a';        // Statuslampe: 'a' = automatisch, sonst feste Farbe zum Testen (g o r b w 0)
String fehlVersion = "";      // Auto-Update dieser Version ist fehlgeschlagen -> nicht endlos wiederholen

// Weboberflaeche: Quelle ist dashboard.html, Dashboard.h wird daraus erzeugt (tools/html2h.py)
#include "Dashboard.h"

// ---------- Uhrzeit (fuer HTTPS noetig: sonst gelten Zertifikate als "noch nicht gueltig") ----------
bool zeitGesetzt = false;

bool ntpZeit() {
  WiFiUDP udp;
  if (!udp.begin(2390)) return false;
  uint8_t pkt[48] = {0};
  pkt[0] = 0b11100011;               // LI, Version 4, Client
  bool ok = false;
  for (int versuch = 0; versuch < 3 && !ok; versuch++) {
    udp.beginPacket("pool.ntp.org", 123);
    udp.write(pkt, sizeof(pkt));
    udp.endPacket();
    unsigned long t0 = millis();
    while (millis() - t0 < 1500) {
      if (udp.parsePacket() >= 48) {
        uint8_t r[48];
        udp.read(r, 48);
        unsigned long sek = ((unsigned long)r[40] << 24) | ((unsigned long)r[41] << 16) | ((unsigned long)r[42] << 8) | r[43];
        set_time(sek - 2208988800UL);  // NTP (1900) -> Unix (1970)
        ok = true;
        break;
      }
      delay(10);
    }
  }
  udp.stop();
  return ok;
}

void zeitSicherstellen() {
  if (zeitGesetzt) return;
  zeitGesetzt = ntpZeit();
  Serial.print("Uhrzeit: ");
  if (zeitGesetzt) { time_t t = time(NULL); Serial.print(ctime(&t)); }
  else Serial.println("NTP fehlgeschlagen");
}

// ---------- HTTPS mit eingebautem Zertifikat ----------
// Die Zertifikatsliste auf dem Board (/wlan/cacert.pem) funktioniert fuer GitHub nicht
// (Fehler -3011). Deshalb wird ISRG Root X1 direkt mitgegeben.
// Rueckgabe: HTTP-Statuscode (200 = ok) oder negativer Fehlercode.
int httpsAbruf(const String& url, mbed::Callback<void(const char*, uint32_t)> cbk) {
  zeitSicherstellen();
  datenAbrufe++;
  abrufZiel = cbk;   // ueber globale Variable, weil mbed::Callback nur kleine Lambdas aufnimmt
  HttpsRequest* req = new HttpsRequest(WiFi.getNetwork(), ISRG_ROOT_X1_PEM, HTTP_GET, url.c_str(),
                                       [](const char* b, uint32_t len) { datenBytes += len; abrufZiel(b, len); });
  HttpResponse* rsp = req->send(NULL, 0);
  int code;
  if (!rsp) {
    code = req->get_error();
    if (code >= 0) code = -1;
  } else {
    unsigned long t0 = millis();
    while (!rsp->is_message_complete() && millis() - t0 < 60000) delay(10);
    code = rsp->is_message_complete() ? (int)rsp->get_status_code() : -2;
  }
  delete req;
  return code;
}

// HTTPS-POST mit beliebigem Inhalt (Sprachaufnahme an jl-parcours). Antwort-Text in 'antwort'.
String* postZiel = nullptr;
int httpsSenden(const char* url, const uint8_t* daten, size_t n, String& antwort) {
  for (unsigned long t0 = millis(); ghLaeuft && millis() - t0 < 8000; ) delay(10);   // GitHub-Abfrage erst fertig werden lassen
  zeitSicherstellen();
  static String ca = String(ISRG_ROOT_X1_PEM) + ISRG_ROOT_X2_PEM;   // minime.love66.app: Kette ueber ISRG Root X2
  antwort = ""; postZiel = &antwort;
  HttpsRequest* req = new HttpsRequest(WiFi.getNetwork(), ca.c_str(), HTTP_POST, url,
                                       [](const char* b, uint32_t len) { for (uint32_t i = 0; i < len && postZiel->length() < 2000; i++) *postZiel += b[i]; });
  req->set_header("X-P1-Token", p1Token.c_str());
  req->set_header("X-P1-Status", statusJson().c_str());
  req->set_header("Content-Type", "application/octet-stream");
  if (postFormat[0]) req->set_header("X-P1-Format", postFormat);
  HttpResponse* rsp = req->send(daten, n);
  int code;
  if (!rsp) { code = req->get_error(); if (code >= 0) code = -1; }
  else {
    unsigned long t0 = millis();
    while (!rsp->is_message_complete() && millis() - t0 < 30000) delay(10);
    code = rsp->is_message_complete() ? (int)rsp->get_status_code() : -2;
  }
  delete req;
  postZiel = nullptr;
  return code;
}

// ---------- WLAN ----------
void wlanScan() {
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; i++) {
    Serial.print("  WLAN: \""); Serial.print(WiFi.SSID(i)); Serial.print("\"  ");
    Serial.print(WiFi.RSSI(i)); Serial.println(" dBm");
  }
  if (n <= 0) Serial.println("  (keine Netze gefunden)");
}

void webSetup() {
  if (WiFi.status() == WL_NO_SHIELD) {
    Serial.println("WLAN-Modul antwortet nicht (WLAN-Firmware fehlt?)");
    return;
  }
  int st = WL_IDLE_STATUS;
  if (!WLAN_EIGENES_NETZ && strlen(WLAN_SSID) > 0) {
    Serial.print("Verbinde mit WLAN '"); Serial.print(WLAN_SSID); Serial.println("' ...");
    for (int i = 0; i < 3 && st != WL_CONNECTED; i++) st = WiFi.begin(WLAN_SSID, WLAN_PASS);
    if (st != WL_CONNECTED) {
      Serial.println("WLAN-Verbindung fehlgeschlagen -> eigenes WLAN. Sichtbare Netze:");
      wlanScan();
      wlanSichtbar = hotspotSichtbar(); wlanNotnetz = true;
    }
  }
  if (st != WL_CONNECTED) {
    st = WiFi.beginAP(AP_SSID, AP_PASS);
    if (st != WL_AP_LISTENING) {
      Serial.print("Eigenes WLAN konnte nicht gestartet werden, Status "); Serial.println(st);
      return;
    }
    Serial.print("Eigenes WLAN '"); Serial.print(AP_SSID); Serial.println("' aktiv");
  }
  delay(500);
  server.begin();
  wlanOk = true; netzT = millis();
  Serial.print("Weboberflaeche: http://"); Serial.println(WiFi.localIP());

  // pruefen, ob OTA moeglich ist
  otaVorbereiten();
  if (otaMeldung.length()) Serial.println(otaMeldung); else Serial.println("OTA bereit");
  Serial.print("Firmware "); Serial.print(FW_VERSION); Serial.print(" vom "); Serial.println(FW_DATUM);
}

void webStatusSeriell() {
  Serial.print("WLAN="); Serial.print(wlanOk ? "ok " : "aus ");
  if (wlanOk) { Serial.print("http://"); Serial.print(WiFi.localIP()); Serial.print(" "); }
  Serial.print("Firmware="); Serial.print(FW_VERSION);
  Serial.print(" GitHub="); Serial.print(neuesteVersion.length() ? neuesteVersion : "-");
  Serial.print(autoUpdate() ? " (Auto-Update an)" : " (Auto-Update aus)");
  if (otaMeldung.length()) { Serial.print(" OTA: "); Serial.print(otaMeldung); }
  Serial.println();
}

// ---------- Ampel: Zustand der Anlage ----------
// 'r' = Fehler oder Not-Aus, 'o' = kein Internet, 'g' = alles ok
bool otaFehler() { return otaMeldung.length() > 0 && !otaMeldung.startsWith("Update laeuft"); }

void otaQuittieren() { if (otaFehler()) otaMeldung = ""; }

char ampel() {
  if (notAus || otaFehler() || m5Verloren || stau || messStoerung.length()) return 'r';
  if (!wlanOk || WiFi.status() != WL_CONNECTED || !internetOk) return 'o';
  return 'g';
}

String ampelGrund() {
  if (notAus) return "Not-Aus";
  if (m5Verloren) return "Verbindung zum M5Stack verloren - Anlage gestoppt";
  if (stau) return "Kugelstau: seit " + String(STAU_S) + " s keine Kugel";
  if (messStoerung.length()) return messStoerung;
  if (otaFehler()) return otaMeldung;
  if (!wlanOk || WiFi.status() != WL_CONNECTED) return "Kein WLAN";
  if (!internetOk) return "Kein Internet";
  return "";
}

// Farbe auf der RGB-LED des Giga (leuchtet bei LOW), Blinkcode auf den Rainbow-LEDs
void ledUpdate() {
  static bool init = false;
  if (!init) {
    pinMode(LEDR, OUTPUT); pinMode(LEDG, OUTPUT); pinMode(LEDB, OUTPUT);
    for (int p : RGB_R) pinMode(p, OUTPUT);
    for (int p : RGB_G) pinMode(p, OUTPUT);
    for (int p : RGB_B) pinMode(p, OUTPUT);
    init = true;
  }
  char a = ampel();
  digitalWrite(LEDR, (a == 'r' || a == 'o') ? LOW : HIGH);
  digitalWrite(LEDG, (a == 'g' || a == 'o') ? LOW : HIGH);   // Rot + Gruen = Orange/Gelb
  digitalWrite(LEDB, HIGH);
  // RGB-Modul oben am Turm (leuchtet bei HIGH); im Testmodus feste Farbe
  char f = lampeModus == 'a' ? a : lampeModus;
  bool r = f == 'r' || f == 'o' || f == 'w', g = f == 'g' || f == 'o' || f == 'w', b = f == 'b' || f == 'w';
  for (int p : RGB_R) digitalWrite(p, r ? HIGH : LOW);
  for (int p : RGB_G) digitalWrite(p, g ? HIGH : LOW);
  for (int p : RGB_B) digitalWrite(p, b ? HIGH : LOW);
  bool an = ledsAn;
  if (an && LED_BLINKCODE) {
    if (a == 'r') an = (millis() / 150) % 2 == 0;
    else if (a == 'o') an = (millis() / 1000) % 2 == 0;
  }
  digitalWrite(LED_1, an ? HIGH : LOW);
  digitalWrite(LED_2, an ? HIGH : LOW);
}

// ---------- HTTP ----------
String statusJson() {
  String s = "{\"aufzug\":";
  s += aufzugAn ? "true" : "false";
  s += ",\"leds\":";   s += ledsAn ? "true" : "false";
  s += ",\"stopp\":";  s += stoppOffen ? "true" : "false";
  s += ",\"weiche\":"; s += weiche.stellung1 ? 1 : 2;
  s += ",\"hebel\":";  s += hebel.stellung1 ? 1 : 2;
  s += ",\"version\":\""; s += FW_VERSION;
  s += "\",\"ip\":\"";    s += WiFi.localIP().toString();
  s += "\",\"datum\":\"";  s += FW_DATUM;
  s += "\",\"uptime\":";   s += String(millis() / 1000);
  s += ",\"rssi\":";        s += String(WiFi.RSSI());
  s += ",\"github\":\""; s += neuesteVersion;
  s += "\",\"auto\":";     s += autoUpdate() ? "true" : "false";
  s += ",\"upd\":";       s += updRest;
  s += ",\"daten\":";     s += String(datenBytes);
  s += ",\"abrufe\":";    s += String(datenAbrufe);
  s += ",\"ampel\":\"";   s += ampel();
  s += "\",\"lampe\":\"";   s += lampeModus;
  s += "\",\"notaus\":";  s += notAus ? "true" : "false";
  s += ",\"kugel\":";     s += kugelDa ? "true" : "false";
  s += ",\"kugeln\":";    s += String(kugelZaehler);
  s += ",\"sensor\":";    s += SENSOR_AN ? "true" : "false";
  s += ",\"styp\":";      s += SENSOR_TYP;
  s += ",\"zeit\":";      s += String((unsigned long)(zeitGesetzt ? time(NULL) : 0));   // Unix-Zeit (fuer die HTTPS-Pruefung am M5)
  s += ",\"stau\":";      s += stau ? "true" : "false";
  s += ",\"sprechen\":";  s += sprechen ? "true" : "false";
  s += ",\"ls\":";        s += String(lsZaehler);
  s += ",\"lsu\":";       s += lsUnterbrochen ? "true" : "false";
  s += ",\"lsb\":";       s += lsBlockiert() ? "true" : "false";
  s += ",\"lsd\":";       s += String(lsDauer);
  s += ",\"lss\":";       s += String(lsStoer);
  s += ",\"m1\":[" + String(m1Letzte) + "," + String(m1N) + "," + String(m1N ? m1Summe / m1N : 0) + "," + String(n1) + "," + String(n1 ? millis() - q1[0] : 0) + "]";
  s += ",\"m2\":[" + String(m2Letzte) + "," + String(m2N) + "," + String(m2N ? m2Summe / m2N : 0) + "," + String(n2) + "," + String(n2 ? millis() - q2[0] : 0) + "]";
  s += ",\"st\":[" + String(STRECKE1_MM) + "," + String(STRECKE2_MM) + "]";
  s += ",\"mstoer\":";    s += messStoerung.length() ? "true" : "false";
  s += ",\"mh\":\"";      s += messHinweis; s += "\"";
  s += ",\"a8\":";        s += String(a8Wert);
  s += ",\"f2\":";        s += String(stoss2Flanken);
  s += ",\"diag\":\"web " + String(dWeb) + " mqtt " + String(dMqtt) + " poll " + String(dPoll) + " send " + String(dSend) + " conn " + String(dConn) + " verb " + String(verbindungen) + " wlan " + String(wlanNeu) + " m5rssi " + String(m5Rssi) + "\"";
  s += ",\"m5\":";        s += m5Status();
  s += ",\"lauf\":";      s += String(laufSekunden());
  s += ",\"taster\":\"";  s += tL.zustand != tL.ruhe ? "1" : "0"; s += tM.zustand != tM.ruhe ? "1" : "0"; s += tR.zustand != tR.ruhe ? "1" : "0"; s += "\"";   // 1 = gedrueckt
  s += ",\"flanken\":";   s += String(stossFlanken);
  s += ",\"stoss\":";     s += stossZeit ? String(min(99999UL, millis() - stossZeit)) : String(99999);
  s += ",\"pegel\":\"";
  for (int i = 0; i < N_SENSOR; i++) { if (i) s += " "; s += SENSOR_NAMEN[i]; s += digitalRead(SENSOR_PINS[i]) ? "=1" : "=0"; }
  s += "\"";
  s += ",\"weihnacht\":"; s += (weihnacht || baumAn) ? "true" : "false";   // Baum an zaehlt als Weihnachtsmodus
  s += ",\"ton\":\"";     s += !weihnacht ? "" : m5Spielt() ? "m5" : "giga"; s += "\"";   // wer die Musik spielt
  s += ",\"liedb\":";     s += String(liedBytes);
  s += ",\"sp\":[" + String(servoPin) + "," + String(servoPuls) + "]";   // Servo: Pin, zuletzt gemessener Puls in us
  s += ",\"lied\":";      s += String(liedBytes / AUDIO_RATE);
  s += ",\"grund\":\"";   s += ampelGrund();
  s += "\",\"ota\":\"";     s += otaMeldung;
  s += "\"}";
  return s;
}

void antwort(WiFiClient& c, const char* typ, const String& body, int code = 200) {
  // In einem Stueck senden: viele kleine Pakete warten sonst jedes auf seine Bestaetigung
  String k; k.reserve(200 + (body.length() < 3000 ? body.length() : 0));
  k += "HTTP/1.1 "; k += code; k += code == 200 ? " OK" : " Fehler";
  k += "\r\nContent-Type: "; k += typ;
  k += "\r\nCache-Control: no-store\r\nContent-Length: "; k += body.length();
  k += "\r\nConnection: close\r\n\r\n";
  if (body.length() < 3000) { k += body; c.print(k); }
  else { c.print(k); c.print(body); }
}

// %XX in URL-Parametern dekodieren
String urlDecode(const String& in) {
  String out;
  for (unsigned i = 0; i < in.length(); i++) {
    char ch = in[i];
    if (ch == '+') out += ' ';
    else if (ch == '%' && i + 2 < in.length()) {
      out += (char)strtol(in.substring(i + 1, i + 3).c_str(), nullptr, 16);
      i += 2;
    } else out += ch;
  }
  return out;
}

String param(const String& pfad, const char* name) {
  String key = String(name) + "=";
  int q = pfad.indexOf('?');
  if (q < 0) return "";
  int p = pfad.indexOf(key, q);
  if (p < 0) return "";
  p += key.length();
  int e = pfad.indexOf('&', p);
  return urlDecode(pfad.substring(p, e < 0 ? pfad.length() : e));
}

// eine Zeile lesen (mit Zeitlimit, damit haengende Clients nichts blockieren)
String zeile(WiFiClient& c, unsigned long timeout) {
  String z;
  unsigned long t0 = millis();
  while (c.connected() && millis() - t0 < timeout) {
    if (c.available()) {
      char ch = c.read();
      if (ch == '\n') return z;
      if (ch != '\r' && z.length() < 300) z += ch;
    }
  }
  return z;
}

void webLoop() {
  if (!wlanOk) return;

  if (otaUrl.length() && !ghLaeuft) { String u = otaUrl; otaUrl = ""; otaStart(u); }
  githubPruefen();
  updatePlanen();

  // Browser oeffnen gern Verbindungen auf Vorrat, ohne etwas zu fragen: darauf nicht warten,
  // sondern in den naechsten Durchlaeufen wieder nachsehen.
  static WiFiClient c;
  static bool offen = false;
  static unsigned long offenT = 0;
  if (!offen) {
    c = server.accept();
    if (!c) return;
    offen = true; offenT = netzT = millis();
  }
  if (!c.available()) {
    if (!c.connected() || millis() - offenT > 300) { c.stop(); offen = false; }
    return;
  }
  offen = false;

  String req = zeile(c, 300);                 // z. B. "GET /cmd?c=a HTTP/1.1"
  if (req.length() == 0) { c.stop(); return; }   // Browser-Vorratsverbindung ohne Anfrage: nichts senden
  long bodyLen = 0;
  while (c.connected()) {                      // Header lesen, nur Content-Length merken
    String h = zeile(c, 150);
    if (h.length() == 0) break;
    h.toLowerCase();
    if (h.startsWith("content-length:")) bodyLen = h.substring(15).toInt();
  }

  int a = req.indexOf(' '), b = req.indexOf(' ', a + 1);
  String pfad = (a > 0 && b > a) ? req.substring(a + 1, b) : "/";

  if (pfad == "/" || pfad.startsWith("/?")) {
    String html = HTML_SEITE;
    String vorschlag = "http://" + c.remoteIP().toString() + ":" + OTA_PORT + "/Parcours1.ota";
    html.replace("%OTA_URL%", vorschlag);
    antwort(c, "text/html; charset=utf-8", html);
  } else if (pfad.startsWith("/status")) {
    antwort(c, "application/json", statusJson());
  } else if (pfad.startsWith("/cmd")) {
    String cm = param(pfad, "c");
    // n = Nummer des Klicks: wiederholt das Dashboard einen Befehl, dessen Antwort verloren ging, nicht doppelt schalten
    static String zuletzt[4]; static int zi = 0;
    String nr = param(pfad, "n"); bool schon = false;
    if (nr.length()) for (auto& z : zuletzt) if (z == nr) schon = true;
    if (nr.length() && !schon) { zuletzt[zi] = nr; zi = (zi + 1) % 4; }
    if (!schon && cm.length() == 1 && strchr("awhslxvjkzq", cm[0])) befehl(cm[0]);
    antwort(c, "application/json", statusJson());
  } else if (pfad.startsWith("/einst")) {
    // /einst -> alle Werte, /einst?k=weiche_ms&v=800 -> setzen, /einst?reset=1 -> Startwerte
    if (param(pfad, "reset") == "1") { einstZuruecksetzen(); einstSenden = true; }
    String k = param(pfad, "k");
    if (k.length() && einstSetzen(k, param(pfad, "v").toInt())) { einstAnwenden(); einstSpeichern(); einstSenden = true; }
    antwort(c, "application/json", einstJson());
  } else if (pfad.startsWith("/liedteil")) {
    // Das M5 holt sich das Lied stueckweise und spielt es selbst ab
    static uint8_t teil[8192];
    long n = constrain(param(pfad, "n").toInt(), 1, (long)sizeof(teil));
    size_t r = liedTeil((uint32_t)max(0L, param(pfad, "ab").toInt()), teil, n);
    c.println("HTTP/1.1 200 OK");
    c.println("Content-Type: application/octet-stream");
    c.println("Cache-Control: no-store");
    c.print("Content-Length: "); c.println(r);
    c.println("Connection: close");
    c.println();
    for (size_t i = 0; i < r; ) { int w = c.write(teil + i, min((size_t)1024, r - i)); if (w <= 0) break; i += w; }
  } else if (pfad.startsWith("/lied")) {
    // Hochladen in Stuecken: POST /lied?off=0 (neu), dann ?off=<bisher> ; GET /lied?loeschen=1
    bool ok = otaBereit;
    if (ok && param(pfad, "loeschen") == "1") { musikAus(); remove(LIED_DATEI); }
    else if (ok && bodyLen > 0) {
      long off = param(pfad, "off").toInt();
      if (off == 0) musikAus();
      FILE* f = fopen(LIED_DATEI, off == 0 ? "wb" : "ab");
      ok = f != nullptr;
      uint8_t buf[1024]; long rest = bodyLen; unsigned long t0 = millis();
      while (ok && rest > 0 && c.connected() && millis() - t0 < 10000) {
        int n = c.read(buf, min((long)sizeof(buf), rest));
        if (n > 0) { fwrite(buf, 1, n, f); rest -= n; t0 = millis(); }
      }
      if (f) fclose(f);
      ok = ok && rest == 0;
    }
    liedPruefen();
    antwort(c, "application/json", String("{\"ok\":") + (ok ? "true" : "false") + ",\"bytes\":" + liedBytes + "}", ok ? 200 : 500);
  } else if (pfad.startsWith("/stimmetest")) {
    // Test der Verbindung zum Sprach-Server ohne Mikrofon: 1 s Stille hochladen (ergibt "nichts verstanden")
    antwort(c, "text/plain; charset=utf-8", "Testaufnahme wird gesendet");
    c.stop();
    if (!aufnahme) return;
    for (uint32_t i = 0; i < MIC_RATE; i++) aufnahme[i] = (i % 7) - 3;
    audioGesamt = MIC_RATE;
    stimmeSenden();
    return;
  } else if (pfad.startsWith("/lampe")) {
    String f = param(pfad, "f");
    if (f.length() == 1 && strchr("agorbw0", f[0])) { lampeModus = f[0]; ledUpdate(); }
    antwort(c, "application/json", statusJson());
  } else if (pfad.startsWith("/github")) {
    githubUpdateAnfordern();
    antwort(c, "text/plain; charset=utf-8", "Update von GitHub gestartet");
  } else if (pfad.startsWith("/update")) {
    String u = param(pfad, "url");
    if (u.startsWith("http://") || u.startsWith("https://")) {
      otaUrl = u;
      antwort(c, "text/plain; charset=utf-8", "Update gestartet: " + u);
    } else {
      antwort(c, "text/plain; charset=utf-8", "url fehlt oder ungueltig", 400);
    }
  } else {
    antwort(c, "text/plain", "nicht gefunden", 404);
  }
  delay(2);
  c.stop();
}

// ---------- OTA ----------
void otaVorbereiten() {
  if (otaBereit) return;
  if (!Arduino_Portenta_OTA::isOtaCapable()) { otaMeldung = "OTA nicht moeglich: Bootloader zu alt"; return; }
  if (!otaObj) otaObj = new Arduino_Portenta_OTA_QSPI(QSPI_FLASH_FATFS_MBR, 2);
  int e = (int)otaObj->begin();
  if (e != 0) { otaMeldung = "OTA-Speicher fehlt (Fehler " + String(e) + ")"; return; }
  otaBereit = true;
  otaMeldung = "";
}

void otaStart(const String& url) {
  allesStopp();
  Serial.print("OTA-Update von "); Serial.println(url);
  otaMeldung = "Update laeuft ...";
  mqttSenden("p1/status", statusJson());   // letzte Nachricht, bevor es still wird
  delay(100);

  otaVorbereiten();
  if (!otaBereit) { Serial.println(otaMeldung); return; }
  Arduino_Portenta_OTA_QSPI& ota = *otaObj;

  unsigned long t0 = millis();
  int n;
  if (url.startsWith("https://")) {
    // selbst laden (eigenes Zertifikat), Datei liegt dann dort, wo die Bibliothek sie erwartet
    FILE* f = fopen("/fs/UPDATE.BIN.LZSS", "wb");
    if (!f) { otaMeldung = "OTA-Datei kann nicht angelegt werden"; Serial.println(otaMeldung); return; }
    uint32_t bytes = 0;
    int code = httpsAbruf(url, [f, &bytes](const char* b, uint32_t len) { fwrite(b, 1, len, f); bytes += len; });
    fclose(f);
    if (code != 200) {
      remove("/fs/UPDATE.BIN.LZSS");
      otaMeldung = "Download fehlgeschlagen (HTTP/Code " + String(code) + ")"; Serial.println(otaMeldung); return;
    }
    Serial.print(bytes); Serial.println(" Bytes geladen, pruefe und entpacke ...");
    n = ota.decompress();     // prueft Laenge, CRC und Board-Kennung
  } else {
    n = ota.downloadAndDecompress(url.c_str(), false);
  }
  if (n <= 0) {
    otaMeldung = "Update-Datei ungueltig (Fehler " + String(n) + ")"; Serial.println(otaMeldung); return;
  }
  Serial.print(n); Serial.print(" Bytes in "); Serial.print((millis() - t0) / 1000.0); Serial.println(" s");

  Arduino_Portenta_OTA::Error e = ota.update();
  if (e != Arduino_Portenta_OTA::Error::None) {
    otaMeldung = "Update fehlgeschlagen (Fehler " + String((int)e) + ")"; Serial.println(otaMeldung); return;
  }
  Serial.println("Neustart - Bootloader spielt neue Firmware ein");
  delay(500);
  ota.reset();
}

// ---------- Auto-Update von GitHub ----------
// GitHub Actions baut bei jedem Push die Firmware und legt sie mit version.txt
// (Commit-Hash) auf GitHub Pages. Der Giga vergleicht regelmaessig und spielt
// eine neue Version selbst ein. Lokal per USB gebaute Firmware ("lokal")
// aktualisiert sich nicht automatisch, damit lokale Tests nicht ueberschrieben werden.

bool autoUpdate() { return strcmp(FW_VERSION, "lokal") != 0; }

int letzterDownloadCode = 0;

String githubVersion() {
  String text;
  int code = httpsAbruf(String(OTA_BASIS) + "/version.txt", [&text](const char* b, uint32_t len) {
    for (uint32_t i = 0; i < len && text.length() < 64; i++) text += b[i];
  });
  letzterDownloadCode = code;
  internetOk = (code == 200);
  if (internetOk) netzT = millis();
  text.trim();
  if (code != 200 || text.length() < 7 || text.length() > 40) return "";
  for (unsigned i = 0; i < text.length(); i++) if (!isHexadecimalDigit(text[i])) return "";
  return text;
}

// Update von GitHub beim naechsten loop ausfuehren (Knopf, serieller Befehl 'u')
void githubUpdateAnfordern() { otaUrl = String(OTA_BASIS) + "/Parcours1.ota"; }

void ghLauf() {
  for (;;) {
    if (ghStart) { ghStart = false; ghVersion = githubVersion(); ghFertig = true; ghLaeuft = false; }
    rtos::ThisThread::sleep_for(std::chrono::milliseconds(50));
  }
}

void githubErgebnis() {
  ghFertig = false;
  String v = ghVersion;
  if (v.length() == 0) {
    Serial.print("GitHub: Version nicht abrufbar (Code "); Serial.print(letzterDownloadCode); Serial.println(")");
    return;
  }
  if (v != neuesteVersion) { Serial.print("GitHub: neueste Version "); Serial.println(v); }
  neuesteVersion = v;
  if (autoUpdate() && v != FW_VERSION && v != fehlVersion) {
    if (!updBereit.length()) {
      Serial.println("GitHub: neue Firmware bereit, warte auf Ruhe");
      if (millis() - aktivT > UPD_RUHE_MS) aktivT = millis() - UPD_RUHE_MS;   // schon lange Ruhe: trotzdem der volle Countdown
    }
    updBereit = v;
  }
}

void updatePlanen() {
  if (aufzugAn || stoppOffen || weiche.aktiv || hebel.aktiv || sprechen || musikLaeuft()) bedient();
  if (!updBereit.length()) { updRest = 0; return; }
  unsigned long ruhe = millis() - aktivT;
  if (ruhe < UPD_RUHE_MS) { updRest = -1; return; }
  if (ruhe < UPD_RUHE_MS + UPD_COUNTDOWN_MS) { updRest = 1 + (UPD_RUHE_MS + UPD_COUNTDOWN_MS - ruhe) / 1000; return; }
  if (ghLaeuft) return;                // die laufende Abfrage erst fertig werden lassen
  String v = updBereit; updBereit = ""; updRest = 0;
  Serial.println("GitHub: Update startet");
  otaStart(String(OTA_BASIS) + "/Parcours1.ota");
  fehlVersion = v;   // nur erreicht, wenn das Update fehlschlug (sonst Neustart)
  Serial.println("GitHub: Auto-Update fehlgeschlagen, erst wieder bei neuer Version oder per Knopf");
}

void githubPruefen() {
  if (ghLaeuft) return;
  if (weiche.aktiv || hebel.aktiv) return;   // kein Update, waehrend eine Weiche faehrt
  if (ghFertig) { githubErgebnis(); return; }
  if (musikLaeuft()) return;
  if (sprechen) return;        // waehrend der Aufnahme nichts blockieren
  if (!erstePruefung && millis() - letztePruefung < UPDATE_PRUEF_MS) return;
  if (erstePruefung && millis() < 5000) return;   // nach dem Start kurz warten
  erstePruefung = false;
  letztePruefung = millis();
  static bool gestartet = false;
  if (!gestartet) { gestartet = true; ghThread.start(ghLauf); }
  ghLaeuft = true; ghStart = true;
}

// Diagnose ('g' im seriellen Monitor): Namensaufloesung und HTTPS-Abruf testen
void githubDiagnose() {
  if (ghLaeuft) { Serial.println("GitHub-Abfrage laeuft gerade, gleich nochmal"); return; }
  IPAddress ip;
  String host = String(OTA_BASIS);
  host.replace("https://", ""); host = host.substring(0, host.indexOf('/'));
  int r = WiFi.hostByName(host.c_str(), ip);
  Serial.print("DNS "); Serial.print(host); Serial.print(" -> "); Serial.print(r == 1 ? "ok " : "Fehler "); Serial.println(ip);
  String v = githubVersion();
  Serial.print("version.txt: HTTP/Code "); Serial.print(letzterDownloadCode); Serial.print(", Inhalt '"); Serial.print(v); Serial.println("'");
}

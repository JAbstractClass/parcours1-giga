// ---------- WLAN: selbst wieder verbinden ----------
// (Dateiname beginnt mit "Web", damit Arduino sie nach Web.ino und WebMqtt.ino einfuegt.)
// Faellt der Hotspot aus oder wirft er den Giga raus, waehlt sich der Giga alle paar Sekunden neu ein.
// Das Einwaehlen dauert Sekunden und laeuft deshalb in einem eigenen Thread: Taster, Sensoren, Servo und
// der M5-Waechter laufen weiter. Solange ist wlanOk = false, die Hauptschleife fasst das Netz dann nicht an.
//
// Netz gilt als weg, wenn das Modul es meldet, 6 s kein Signal da ist (RSSI 0) oder 3 min lang gar nichts
// mehr ankam (kein GitHub, kein M5, kein Browser) - so haengen iPhone-Hotspots manchmal.
// War der Hotspot beim Einschalten aus, laeuft das eigene Notfall-WLAN. Taucht der Hotspot auf, startet der
// Giga neu (nur im Stillstand und wenn niemand im Notfall-WLAN ist) und ist dann im richtigen Netz.
const unsigned long WLAN_STILL_MS = 180000, WLAN_PAUSE_MS = 5000, WLAN_HAENGT_MS = 120000, WLAN_SUCH_MS = 60000;
rtos::Thread wlanThread(osPriorityNormal, 8 * 1024, nullptr, "wlan");
volatile bool wlanStart = false, wlanLaeuft = false, wlanErgebnis = false;
volatile bool wlanNurSuchen = false;
unsigned long wlanT = 0, wlanWegT = 0, wlanSignalT = 0;

bool hotspotSichtbar() {
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; i++) if (strcmp(WiFi.SSID(i), WLAN_SSID) == 0) return true;
  return false;
}

void wlanLauf() {
  for (;;) {
    if (wlanStart) {
      wlanStart = false;
      if (wlanNurSuchen) wlanErgebnis = hotspotSichtbar();
      else { WiFi.disconnect(); wlanErgebnis = WiFi.begin(WLAN_SSID, WLAN_PASS) == WL_CONNECTED; }
      wlanLaeuft = false;
    }
    rtos::ThisThread::sleep_for(std::chrono::milliseconds(50));
  }
}

void wlanAnstossen(bool nurSuchen) {
  static bool gestartet = false;
  if (!gestartet) { gestartet = true; wlanThread.start(wlanLauf); }
  wlanT = millis(); wlanNurSuchen = nurSuchen; wlanLaeuft = true; wlanStart = true;
}

bool stehtAlles() { return !aufzugAn && !stoppOffen && !weiche.aktiv && !hebel.aktiv && !sprechen && !musikLaeuft(); }

void wlanUpdate() {
  if (WLAN_EIGENES_NETZ || strlen(WLAN_SSID) == 0) return;
  static bool lief = false;             // Thread war unterwegs, Ergebnis noch nicht abgeholt
  static bool wiederda = false;

  if (wlanLaeuft) {
    lief = true;
    // Das WLAN-Modul antwortet gar nicht mehr: im Stillstand neu starten
    if (millis() - wlanT > WLAN_HAENGT_MS && stehtAlles()) { Serial.println("WLAN-Modul haengt -> Neustart"); delay(100); NVIC_SystemReset(); }
    return;
  }

  if (wlanNotnetz) {                    // eigenes Notfall-WLAN: nach dem Hotspot Ausschau halten
    if (lief) {
      lief = false;
      if (wlanErgebnis && stehtAlles() && WiFi.status() != WL_AP_CONNECTED) { Serial.println("Hotspot ist da -> Neustart"); delay(100); NVIC_SystemReset(); }
    }
    // war er schon beim Einschalten sichtbar (z. B. falsches Passwort), nur alle 5 min neu probieren
    if (stehtAlles() && WiFi.status() != WL_AP_CONNECTED && millis() - wlanT > (wlanSichtbar ? 5 * WLAN_SUCH_MS : WLAN_SUCH_MS)) wlanAnstossen(true);
    return;
  }

  if (wlanOk) {
    static unsigned long pruefT = 0;
    if (millis() - pruefT < 1000) return;
    if (pruefT == 0 || millis() - pruefT > 5000) wlanSignalT = millis();   // Start oder Hauptschleife war blockiert
    pruefT = millis();
    if (WiFi.RSSI() != 0) wlanSignalT = millis();
    const char* warum = WiFi.status() != WL_CONNECTED ? "getrennt" : millis() - wlanSignalT > 6000 ? "kein Signal"
                      : millis() - netzT > WLAN_STILL_MS ? "keine Daten" : nullptr;
    if (!warum) return;
    Serial.print("WLAN weg ("); Serial.print(warum); Serial.println(") -> verbinde neu");
    wlanOk = false; internetOk = false; wlanWegT = millis(); wiederda = false;
    mqttNetz.stop();
    if (udpAn) { suchUdp.stop(); udpAn = false; }
    brokerBekannt = false; mqttPause = 0;
    wlanAnstossen(false);
    return;
  }

  if (!wlanWegT) return;                // WLAN-Modul war schon beim Start nicht da
  if (lief) { lief = false; wiederda = wlanErgebnis; wlanT = millis(); }
  if (wiederda) {
    wiederda = false; wlanOk = true; wlanNeu++;
    netzT = wlanSignalT = millis(); letztePruefung = millis() - UPDATE_PRUEF_MS;   // gleich nachsehen, ob Internet da ist
    Serial.print("WLAN wieder da nach "); Serial.print((millis() - wlanWegT) / 1000); Serial.print(" s: http://"); Serial.println(WiFi.localIP());
  } else if (millis() - wlanT > WLAN_PAUSE_MS) wlanAnstossen(false);
}

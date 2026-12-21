// Parcours 1 - fischertechnik Dynamic XXL
// Mega-F5 Shield auf Arduino Giga R1 WiFi
// Belegung laut "Verkabelung_Parcours1_Arduino 2.pdf" (inkl. handschriftlicher Taster-Notiz)
//
// Taster: beim Start NICHT druecken - der Ruhezustand wird dann gemessen.
// Bedienung per Taster:
//   T_M (Mitte)  -> Kettenaufzug AN/AUS
//   T_L (links)  -> Sprechtaste (ohne Funktion, seit das Mikrofon ausgebaut ist; A7 ist jetzt die Lichtschranke)
//   T_R (rechts) -> alle Stoerungen quittieren (Not-Aus, Kugelstau, M5 verloren, Zeitmessung); Aufzug bleibt aus
//                   (Weiche 2 / Weichenhebel schaltet man im Dashboard, am M5 oder mit 'h')
// Stoppstelle: oeffnet automatisch alle STOPP_INTERVALL_MS kurz, solange der Aufzug laeuft.
//
// Serieller Monitor (115200 Baud):
//   a = Aufzug   w = Stellweiche   h = Weichenhebel   s = Stoppstelle
//   l = LEDs     t = Taster-Rohwerte   ? = Status
//   m = Taster-Rohwerte live an/aus      p = alle Analogpins
//   x = alles stoppen   n = WLANs in Reichweite anzeigen
//   g = GitHub-Verbindung testen   u = Update von GitHub jetzt laden   v = Servo-Test   j = Weihnachtsmodus
//   k = Lichtschranke neu einlernen (Ruhepegel)   z = Murmelzaehler der Lichtschranke auf 0
//   q = alle Stoerungen quittieren (auch Not-Aus), startet nichts
//
// Zeitmessung: zwei Wege enden beide am Shock-Sensor unten (A8), der jede Murmel bekommt:
//   Weg 1: Shock oben (A6, Stoppstelle) -> Freigabe startet die Zeit -> Shock unten (220 cm)
//   Weg 2: Lichtschranke (A7) startet die Zeit -> Shock unten
//   Kommt eine gestartete Murmel nicht innerhalb MESS_TIMEOUT_S unten an -> Stoerung.
//
// WLAN, Weboberflaeche und OTA-Update: siehe Web.ino und arduino_secrets.h

#include <Servo.h>
#include <Arduino_AdvancedAnalog.h>
#include "SDRAM.h"
#include "Typen.h"
#include <mbed.h>
#include <WiFi.h>   // hier, damit die Arduino-Prototypen fuer Web.ino WiFiClient kennen

// ---------- Pinbelegung ----------
const int AUFZUG_A    = 4;   // M2 (PWM)
const int AUFZUG_B    = 5;   // M2 (PWM)
const int WEICHE_A    = 6;   // M3 Stellweiche Flexschiene
const int WEICHE_B    = 7;   // M3
const int HEBEL_A     = 8;   // M4 Stellweiche mit Weichenhebel
const int HEBEL_B     = 9;   // M4
const int LED_1       = 16;  // M1 Klemme 16 -> LED -> GND
const int LED_2       = 17;  // M1 Klemme 17 -> LED -> GND
const int SERVO_STOPP = 2;   // SERVO 1 (3-polig: Signal an ~2, VCC, GND)
// Weihnachtsbaum: Relaismodul am Pfostenstecker SERVO 2 (Signal an ~3 -> IN, VCC, GND).
// Geht mit dem Weihnachtsmodus an und aus (auch ohne hochgeladenes Lied).
const int BAUM_RELAIS = 3;
const bool BAUM_AKTIV_LOW = false;   // true, falls das Relais bei LOW anzieht (Baum dann genau verkehrt herum)
bool baumAn = false;
int SERVO_AN_2 = 0;                  // 1 = Stoppstelle steckt an SERVO 2 (z. B. wenn D2 defekt ist); das Baum-Relais ist dann ohne Funktion
int servoPin = SERVO_STOPP;          // Pin, an dem der Servo gerade betrieben wird
void setBaum(bool an) {
  baumAn = an;
  if (servoPin != BAUM_RELAIS) digitalWrite(BAUM_RELAIS, an != BAUM_AKTIV_LOW ? HIGH : LOW);
  Serial.println(an ? "Weihnachtsbaum AN" : "Weihnachtsbaum AUS");
}
// Optional: RGB-LED-Modul (Sensorkit B09) als Statuslampe oben am Turm, "-" an GND.
// Beide Anschlussmoeglichkeiten werden gleichzeitig angesteuert:
//   R -> IN A0 oder D18,  G -> IN A1 oder D19,  B -> IN A2
const int RGB_R[] = {A0, 18};
const int RGB_G[] = {A1, 19};
const int RGB_B[] = {A2};

// Kugelsensor an der Stoppstelle, OUT an IN A6, Versorgung 3,3 V (nie 5 V - A6 vertraegt hoechstens 3,3 V!).
// Zwei Arten (Einstellung sensor_typ):
//   0 = Reflex-/Lichtsensor (B04): meldet LOW, solange eine Kugel davor liegt
//   1 = Erschuetterungssensor (Shock, B23): kurzer Impuls, wenn eine Kugel aufschlaegt -> per Interrupt gezaehlt
const int SENSOR_PINS[] = {A6};
const char* SENSOR_NAMEN[] = {"A6"};
const int N_SENSOR = 1;
// Lautsprecher (2 Pins): ein Pin an P15 der 8er-Stiftleiste unten (= D15), der andere an GND.
// Unbedingt mindestens 470 Ohm in Reihe: der Giga-Pin liefert nur wenige mA (16-Ohm-Lautsprecher direkt = Pin kaputt).
// D15 liefert das Audiosignal als schnelle PWM. Teilt sich der Timer mit einem Motor-Pin, laeuft dessen PWM
// waehrend der Musik ebenfalls schnell; nach der Musik wird der Takt wieder auf 500 Hz gesetzt.
const int LAUTSPR_A = 15;      // PWM
// Schaltbarer Zusatzausgang auf M5 (Giga-Pins 10/11). Wird per Poti auf 5 V geteilt. Default aus.
const int ZUSATZ_A = 11;
const int ZUSATZ_B = 10;
int ZUSATZ_STROM = 0;
void zusatzStromSetzen() { pinMode(ZUSATZ_B, OUTPUT); pinMode(ZUSATZ_A, OUTPUT);
  analogWrite(ZUSATZ_B, 0); analogWrite(ZUSATZ_A, ZUSATZ_STROM ? 255 : 0); }
// Fuer deutlich mehr Lautstaerke: Lautsprecher stattdessen an M6 (Buchsen D12/D13) mit ca. 100 Ohm in Reihe.
// Dort treibt der Motortreiber ihn mit 9 V. Beide Ausgaenge spielen gleichzeitig.
const int LAUTSPR_M6 = 13;     // PWM (Timer TIM12)
const int LAUTSPR_M6_GND = 12; // bleibt LOW

const int TASTER_L = A5;     // T_L = Sprechtaste
const int MIKROFON = A7;     // frueher Mikrofon - ausgebaut, A7 ist jetzt die Lichtschranke
// Lichtschranke (digitaler Ausgang DOUT) an IN A7, Versorgung 3,3 V (A7 vertraegt hoechstens 3,3 V).
// A7 (PA0) teilt sich beim STM32 die Interrupt-Leitung EXTI0 mit A6 (PC0, Shock-Sensor) -> kein attachInterrupt,
// stattdessen tastet ein Timer den Pin mit 4 kHz ab (unabhaengig davon, wie lange loop() gerade haengt).
const int LICHTSCHRANKE = A7;
// Zweiter Shock-Sensor (unten) an IN A8, Versorgung 3,3 V. A8 ist am Giga ein reiner Analog-Pin (PC2_C, ADC3):
// kein digitalRead, kein Interrupt. Ein Timer liest ihn alle 200 us direkt ueber die ADC3-Register.
// (Die AdvancedADC-Bibliothek ginge nicht: sie taktet ADC3 mit TIM3, und TIM3 macht die PWM der Weiche an D7.)
const int TASTER_M = A4;     // T_M
const int TASTER_R = A3;     // T_R

// ---------- Kalibrierung ----------
// Startwerte. Im Dashboard unter "Einstellen" live aenderbar; geaenderte Werte
// speichert der Giga im Flash (/fs/einst.txt), sie gelten auch nach Neustart und Update.
int AUFZUG_PWM         = 200;   // 0..255, Geschwindigkeit Kettenaufzug
int AUFZUG_UMKEHREN    = 0;     // 1, falls Aufzug falsch herum laeuft
// Weichenmotoren: Kraft (0..255) und Fahrzeit bis Anschlag, je Weiche einzeln.
// Kommt eine Weiche nicht bis zum Anschlag: Fahrzeit erhoehen. Brummt sie am Anschlag: verringern.
int WEICHE_PWM         = 255;   // Weiche 1 (Flexschiene, M3)
int WEICHE_PULS_MS     = 750;
int WEICHE_UMKEHREN    = 0;
int HEBEL_PWM          = 180;   // Weiche 2 (Weichenhebel, M4)
int HEBEL_PULS_MS      = 350;
int HEBEL_UMKEHREN     = 0;
// Rainbow-LEDs koennen ihre Farbe nicht waehlen -> Zustand als Blinkcode:
// Dauerlicht = alles ok, langsam blinken = kein Internet, schnell blinken = Fehler / Not-Aus
int LED_BLINKCODE      = 1;
int STOPP_ZU           = 60;    // Servo-Winkel: Kugel gestoppt
int STOPP_AUF          = 120;   // Servo-Winkel: Kugel frei
int STOPP_OFFEN_MS     = 180;   // Freigabe: so lange offen, dann sofort wieder zu
int STOPP_TEMPO        = 0;     // 0 = Servo faehrt so schnell er kann, sonst Grad pro 10 ms
int STOPP_AUTOMATIK    = 1;     // Stoppstelle automatisch takten, solange der Aufzug laeuft
int STOPP_INTERVALL_MS = 8000;  // Abstand zwischen automatischen Freigaben
int SENSOR_AN          = 1;     // 1 = Stoppstelle gibt nur frei, wenn der Sensor eine Kugel sieht
int SENSOR_INV         = 0;     // 1, falls der Sensor "Kugel" und "keine Kugel" vertauscht meldet
int STOPP_NACHLAUF_MS  = 120;   // mit Sensor: so lange nach dem Durchrollen noch offen, dann zu
int SENSOR_TYP         = 1;     // 0 = Reflex (Kugel liegt davor), 1 = Shock (Kugel schlaegt auf)
const unsigned long SHOCK_RUHE_MS = 600;     // Shock: so lange nach dem Aufprall warten, bis die Kugel wirklich an der Stoppstelle liegt
int SENSOR_SPERR_MS    = 150;   // Shock: Mindestabstand zwischen zwei Kugeln (Prellen der Feder ausblenden)
int STAU_S             = 30;    // Kugelstau melden, wenn der Aufzug so lange laeuft, ohne dass eine Kugel ankommt (0 = aus)
int M5_WAECHTER        = 1;     // 1 = Anlage stoppt, wenn das verbundene M5Stack nicht mehr antwortet
int LS_FILTER_MS       = 2;     // Lichtschranke: so lange muss ein Pegel stabil sein, damit er zaehlt (filtert Stoerspitzen)
int LS_SPERR_MS        = 20;    // Lichtschranke: Mindestabstand zwischen zwei Murmeln
int MESS_TIMEOUT_S     = 50;    // so lange darf eine Murmel von Sensor zu Sensor brauchen, sonst Stoerung
int STRECKE1_MM        = 2200;  // Bahnlaenge Shock oben (Stoppstelle) -> Shock unten, fuer die Geschwindigkeit
int STRECKE2_MM        = 1200;  // Bahnlaenge Lichtschranke -> Shock unten
int S2_EMPF            = 10;    // Shock unten: Empfindlichkeit 1..10 (wie SENSOR_EMPF)
int S2_SPERR_MS        = 500;   // Shock unten: Mindestabstand zwischen zwei Murmeln (Nachhuepfen ausblenden)
int SENSOR_EMPF        = 10;    // Shock: Empfindlichkeit 1..10. 10 = schon ein einziger Kontakt-Zucker zaehlt,
                                // niedriger = es braucht mehr Zucker innerhalb von 50 ms (filtert Motor-Vibration)
const unsigned long ENTPRELL_MS = 40;

// ---------- Zustand ----------
Servo stopp;
int servoIst = -1, servoSoll = 60;     // aktueller und Ziel-Winkel
unsigned long servoSchritt = 0;
void servoSchreiben(int w) { servoIst = w; stopp.write(w); }
// Ziel setzen; mit STOPP_TEMPO > 0 faehrt servoUpdate() langsam hin
void servoWinkel(int w) {
  servoSoll = constrain(w, 0, 180);
  if (STOPP_TEMPO <= 0 || servoIst < 0) servoSchreiben(servoSoll);
}
// Servo auf die eingestellte Buchse legen (SERVO 1 = D2, SERVO 2 = D3)
void servoBuchse() {
  int soll = SERVO_AN_2 ? BAUM_RELAIS : SERVO_STOPP;
  if (soll == servoPin) return;
  stopp.detach();
  pinMode(servoPin, OUTPUT); digitalWrite(servoPin, LOW);
  servoPin = soll;
  stopp.attach(servoPin);
  servoSchreiben(servoSoll);
  setBaum(baumAn);
  Serial.print("Servo jetzt an D"); Serial.println(servoPin);
}
// Laengster HIGH-Puls (us) am Servo-Pin, direkt am Pin zurueckgelesen: 0 = dauernd LOW, -1 = dauernd HIGH.
// Nicht mit digitalRead: das wuerde den Pin auf Eingang umschalten.
int servoPuls = -2;                    // -2 = noch nicht gemessen
void servoMessen() {
  uint32_t pn = digitalPinToPinName(servoPin);
  GPIO_TypeDef* port = (GPIO_TypeDef*)(GPIOA_BASE + STM_PORT(pn) * 0x400UL);
  uint32_t maske = 1UL << STM_PIN(pn), t0 = micros(), an = 0, laengster = 0;
  bool hoch = false, tief = false, war = true;            // war = true: angebrochenen Puls am Anfang nicht mitzaehlen
  while (micros() - t0 < 65000) {
    bool h = port->IDR & maske; uint32_t t = micros();
    if (h) hoch = true; else tief = true;
    if (h && !war) an = t;
    if (!h && war && an) laengster = max(laengster, t - an);
    war = h;
  }
  servoPuls = !hoch ? 0 : !tief ? -1 : (int)laengster;
}
void servoUpdate() {
  servoBuchse();
  if (servoIst == servoSoll || millis() - servoSchritt < 10) return;
  servoSchritt = millis();
  int d = servoSoll - servoIst, s = max(1, STOPP_TEMPO);
  servoSchreiben(servoIst + constrain(d, -s, s));
}
bool aufzugAn = false, ledsAn = true, stoppOffen = false;
bool notAus = false;            // 'x' gedrueckt: bleibt rot, bis der Aufzug wieder gestartet wird
bool m5Verloren = false;        // Verbindung zum M5Stack weg -> sicherer Zustand (WebMqtt.ino)
bool einstSenden = false;
String statusJson();       // Einstellungen per MQTT neu an das M5 schicken
bool stau = false;              // Stoerung: Aufzug laeuft, aber seit STAU_S keine Kugel
String messStoerung = "";       // Stoerung der Zeitmessung (Murmel nicht angekommen), leer = keine
unsigned long letzteKugelT = 0;
unsigned long laufMs = 0, laufSeit = 0;   // Betriebszeit des Aufzugs seit Neustart
// Diagnose: laengste Dauer je Teil der Hauptschleife in den letzten 3 s (im Status als "diag")
unsigned long dWeb = 0, dMqtt = 0, dRest = 0, dWebA = 0, dMqttA = 0, dRestA = 0, dT = 0;
unsigned long dPoll = 0, dSend = 0, dConn = 0, dPollA = 0, dSendA = 0, dConnA = 0, dMT = 0; uint32_t verbindungen = 0;
volatile int m5Rssi = 0;       // WLAN-Staerke des M5 (kommt mit dem Lebenszeichen)
bool m5Ton = false;            // M5 meldet im Lebenszeichen, dass es das Lied selbst abspielen kann
bool weicheLinks = true, hebelLinks = true;
unsigned long stoppZeit = 0;
bool live = false;              // 'm': Tasterwerte laufend ausgeben
unsigned long liveZeit = 0;

// speed: -255..255 (Vorzeichen = Richtung, 0 = aus)
void motor(int pinA, int pinB, int speed) {
  analogWrite(pinA, speed > 0 ? speed : 0);
  analogWrite(pinB, speed < 0 ? -speed : 0);
}

// ---------- Weichen: nicht-blockierender Stellpuls ----------
Stellmotor weiche = {WEICHE_A, WEICHE_B, "Weiche", true, 0, false, &WEICHE_PWM, &WEICHE_PULS_MS, &WEICHE_UMKEHREN};
Stellmotor hebel  = {HEBEL_A,  HEBEL_B,  "Hebel",  true, 0, false, &HEBEL_PWM,  &HEBEL_PULS_MS,  &HEBEL_UMKEHREN};

void umschalten(Stellmotor& m) {
  if (m.aktiv) return;                 // laeuft noch
  m.stellung1 = !m.stellung1;
  int p = (m.stellung1 != (*m.umk != 0)) ? *m.pwm : -*m.pwm;
  motor(m.pinA, m.pinB, p);
  m.start = millis();
  m.aktiv = true;
  Serial.print(m.name);
  Serial.println(m.stellung1 ? ": Stellung 1" : ": Stellung 2");
}

// gezielt in eine Stellung fahren - auch wenn sie dort angeblich schon steht.
// So stimmen Anzeige und Weiche danach sicher ueberein (z. B. nach einem abgebrochenen Stellpuls).
void stellen(Stellmotor& m, bool stellung1) {
  if (m.aktiv) return;                 // laeuft noch
  m.stellung1 = !stellung1;            // umschalten() dreht das um und faehrt zur Zielstellung
  umschalten(m);
}

void stellUpdate(Stellmotor& m) {
  if (m.aktiv && millis() - m.start >= (unsigned long)*m.pulsMs) {
    motor(m.pinA, m.pinB, 0);
    m.aktiv = false;
  }
}

// ---------- Taster (zwischen A-Pin und GND) ----------
Taster tL = {TASTER_L, false, false, false, 0};
Taster tM = {TASTER_M, false, false, false, 0};
Taster tR = {TASTER_R, false, false, false, 0};

// Taster digital lesen (interner Pull-up; Taster schaltet nach GND -> LOW).
// Analog geht hier nicht zuverlaessig: alle Analogpins zeigen mit dem Shield konstant 1023.
bool pegel(int pin) { return digitalRead(pin) == HIGH; }

void tasterInit(Taster& t) {
  pinMode(t.pin, INPUT_PULLUP);
  delay(5);
  t.ruhe = t.roh = t.zustand = pegel(t.pin);
  t.seit = millis();
}

// liefert true genau beim Druecken (Wechsel weg vom Ruhepegel)
bool gedrueckt(Taster& t) {
  bool r = pegel(t.pin);
  if (r != t.roh) { t.roh = r; t.seit = millis(); }
  if (millis() - t.seit >= ENTPRELL_MS && t.zustand != t.roh) {
    t.zustand = t.roh;
    return t.zustand != t.ruhe;
  }
  return false;
}

// ---------- Funktionen ----------
// Alle Stoerungen sofort quittieren, ohne etwas zu starten (rechter Taster, 'q', Dashboard).
// Liegt eine Ursache weiter an, meldet die jeweilige Ueberwachung sie neu.
void messQuittieren();
void quittieren() {
  bool war = notAus || m5Verloren || stau || messStoerung.length() || otaFehler();
  notAus = false; m5Verloren = false; stau = false; letzteKugelT = millis();
  messQuittieren();
  otaQuittieren();
  ledUpdate();
  Serial.println(war ? "Stoerungen quittiert" : "Quittieren: keine Stoerung aktiv");
}

void setAufzug(bool an) {
  bedient();
  if (an && !aufzugAn) laufSeit = millis();
  if (!an && aufzugAn) laufMs += millis() - laufSeit;
  aufzugAn = an;
  if (an) { notAus = false; m5Verloren = false; stau = false; messStoerung = ""; letzteKugelT = millis(); }   // Starten quittiert Stoerungen
  int v = an ? AUFZUG_PWM : 0;
  motor(AUFZUG_A, AUFZUG_B, AUFZUG_UMKEHREN ? -v : v);
  stoppZeit = millis();
  Serial.println(an ? "Aufzug AN" : "Aufzug AUS");
}

void setLeds(bool an) {
  ledsAn = an;
  ledUpdate();
  Serial.println(an ? "LEDs AN" : "LEDs AUS");
}

void setStopp(bool offen) {
  stoppOffen = offen;
  servoWinkel(offen ? STOPP_AUF : STOPP_ZU);
  stoppZeit = millis();
  Serial.println(offen ? "Stoppstelle offen" : "Stoppstelle zu");
}

// ---------- Kugelsensor ----------
bool kugelDa = false, kugelRoh = false;
unsigned long kugelSeit = 0, kugelWeg = 0;
unsigned long kugelAnT = 0;     // Shock: erster Aufprall der wartenden Kugel
uint32_t kugelZaehler = 0;      // Kugeln, die durch die Stoppstelle gerollt sind (seit Neustart)

bool sensorRoh() {
  bool r = false;                              // Modul zieht DOUT auf LOW, wenn es etwas sieht
  for (int i = 0; i < N_SENSOR; i++) if (digitalRead(SENSOR_PINS[i]) == LOW) r = true;
  return SENSOR_INV ? !r : r;
}

// Shock: Impulse sind oft kuerzer als ein loop-Durchlauf -> jede Flanke per Interrupt mitzaehlen
volatile uint32_t stossFlanken = 0;
uint32_t stossGesehen = 0;
unsigned long stossZeit = 0;
void stossIsr() { stossFlanken++; }

// Shock-Auswertung (fuer A6 und A8): f = bisher gezaehlte Flanken. Eine Kugel gilt als erkannt, wenn innerhalb
// von 50 ms genug Flanken kommen (Empfindlichkeit) und seit der letzten Kugel sperrMs vergangen sind.
bool stossPruefen(uint32_t f, uint32_t& gesehen, uint32_t& burstF, unsigned long& burstT, bool& burst, unsigned long& zeit, int empf, int sperrMs) {
  if (burst && millis() - burstT > 50) burst = false;                 // zu wenig Zucker: war nur Rauschen
  if (f == gesehen) return false;
  if (!burst) { burst = true; burstT = millis(); burstF = gesehen; }
  gesehen = f;
  uint32_t noetig = 11 - constrain(empf, 1, 10);
  if (f - burstF >= noetig && millis() - zeit >= (unsigned long)sperrMs) {   // neue Kugel, nicht nur Nachschwingen
    burst = false;
    zeit = millis();
    return true;
  }
  return false;
}

void sensorUpdate() {
  if (SENSOR_TYP == 1) {
    static uint32_t burstF = 0; static unsigned long burstT = 0; static bool burst = false;
    if (stossPruefen(stossFlanken, stossGesehen, burstF, burstT, burst, stossZeit, SENSOR_EMPF, SENSOR_SPERR_MS)) {
      if (!kugelDa) kugelAnT = millis();
      kugelDa = true;                               // wartet jetzt an der Stoppstelle, bis freigegeben wird
      if (SENSOR_AN) { kugelZaehler++; letzteKugelT = millis(); stau = false; Serial.print("Kugel angekommen (Stoss), Zaehler "); Serial.println(kugelZaehler); }
    }
    return;
  }
  bool r = sensorRoh();
  if (r != kugelRoh) { kugelRoh = r; kugelSeit = millis(); }
  if (millis() - kugelSeit < 25 || kugelDa == kugelRoh) return;   // entprellen
  kugelDa = kugelRoh;
  if (!kugelDa) {                                 // Kugel hat den Sensor verlassen = durchgerollt
    kugelWeg = millis();
    if (SENSOR_AN) { kugelZaehler++; letzteKugelT = millis(); stau = false; Serial.print("Kugel durch, Zaehler "); Serial.println(kugelZaehler); }
  }
}

// ---------- Shock-Sensor unten an A8 (reiner Analog-Pin, per ADC3-Register abgetastet) ----------
mbed::Ticker a8Tick;
volatile uint32_t stoss2Flanken = 0;    // Pegelwechsel an A8 (wie stossFlanken an A6)
volatile uint32_t stoss2T = 0;          // millis() der ersten Flanke eines Stosses (nach >= 30 ms Ruhe) = Ankunftszeit
volatile uint32_t stoss2LetzteT = 0;
volatile uint16_t a8Wert = 0;           // letzter Messwert, auf 0..1023 skaliert (Diagnose)
volatile bool a8Hoch = true;
uint32_t a8Voll = 65535;                // Vollausschlag des ADC (haengt von der Aufloesung ab, die mbed eingestellt hat)
bool a8Ok = false;
uint32_t s2Gesehen = 0, s2BurstF = 0; unsigned long s2BurstT = 0, s2Zeit = 0; bool s2Burst = false;
const uint32_t ADC_CR_RS = ADC_CR_ADCAL | ADC_CR_JADSTP | ADC_CR_ADSTP | ADC_CR_JADSTART | ADC_CR_ADSTART | ADC_CR_ADDIS | ADC_CR_ADEN;

// CR-Bits vom Typ "rs" nie zuruecklesen und wieder schreiben (wie LL_ADC_Enable / LL_ADC_REG_StartConversion)
void adc3Setzen(uint32_t bit) { ADC3->CR = (ADC3->CR & ~ADC_CR_RS) | bit; }

void a8Isr() {                          // alle 200 us
  if (!(ADC3->CR & ADC_CR_ADEN)) return;
  if (ADC3->ISR & ADC_ISR_EOC) {
    uint32_t v = ADC3->DR;              // Lesen loescht EOC
    a8Wert = v * 1023 / a8Voll;
    bool h = a8Hoch ? v > a8Voll * 2 / 5 : v > a8Voll * 3 / 5;   // Schaltschwellen mit Hysterese
    if (h != a8Hoch) {
      a8Hoch = h;
      uint32_t t = millis();
      if (t - stoss2LetzteT > 30) stoss2T = t;
      stoss2LetzteT = t;
      stoss2Flanken++;
    }
  }
  if (!(ADC3->CR & ADC_CR_ADSTART)) adc3Setzen(ADC_CR_ADSTART);   // naechste Wandlung
}

void a8Setup() {
  analogRead(A8);                       // mbed richtet ADC3 ein: Takt, Kalibrierung, Kanal INP0, Analogschalter PC2_C
  uint32_t res = (ADC3->CFGR & ADC_CFGR_RES) >> ADC_CFGR_RES_Pos;
  a8Voll = res == 0 ? 65535 : (res == 1 || res == 5) ? 16383 : (res == 2 || res == 6) ? 4095 : res == 3 ? 1023 : 255;
  ADC3->ISR = ADC_ISR_ADRDY;
  if (!(ADC3->CR & ADC_CR_ADEN)) adc3Setzen(ADC_CR_ADEN);
  unsigned long t = millis();
  while (!(ADC3->ISR & ADC_ISR_ADRDY) && millis() - t < 20) {}
  a8Ok = (ADC3->CR & ADC_CR_ADEN) != 0;
  adc3Setzen(ADC_CR_ADSTART);
  t = millis();
  while (!(ADC3->ISR & ADC_ISR_EOC) && millis() - t < 5) {}
  uint32_t v = ADC3->DR;
  a8Hoch = v > a8Voll / 2;              // Ruhepegel uebernehmen, damit der Start keine Flanke zaehlt
  a8Wert = v * 1023 / a8Voll;
  adc3Setzen(ADC_CR_ADSTART);
  a8Tick.attach(&a8Isr, std::chrono::microseconds(200));
  Serial.print("Shock unten A8: "); Serial.print(a8Ok ? "ADC3 laeuft" : "ADC3 startet nicht");
  Serial.print(", Ruhewert "); Serial.print(a8Wert); Serial.println("/1023");
}

// ---------- Zeitmessung: Weg 1 Shock oben (A6) -> Shock unten (A8), Weg 2 Lichtschranke (A7) -> Shock unten ----------
// Je Weg eine Warteschlange mit Startzeiten, damit auch mehrere Murmeln gleichzeitig unterwegs sein duerfen.
const int MQ = 8;
unsigned long q1[MQ], q2[MQ];           // Weg 1: Freigabezeiten an der Stoppstelle, Weg 2: Zeiten an der Lichtschranke
int n1 = 0, n2 = 0;
uint32_t m1Letzte = 0, m1N = 0, m1Summe = 0;   // Weg 1: letzte Zeit (ms), Anzahl, Summe fuer den Schnitt
uint32_t m2Letzte = 0, m2N = 0, m2Summe = 0;
unsigned long letzteAnkunft2 = 0;
String messHinweis = ""; unsigned long messHinweisT = 0;

void qRein(unsigned long* q, int& n, unsigned long t) {
  if (n == MQ) { for (int i = 1; i < MQ; i++) q[i - 1] = q[i]; n--; }   // voll: aelteste verwerfen
  q[n++] = t;
}
unsigned long qRaus(unsigned long* q, int& n) {
  unsigned long t = q[0];
  for (int i = 1; i < n; i++) q[i - 1] = q[i];
  n--;
  return t;
}

void messHinweisSetzen(const String& h) {
  messHinweis = h; messHinweisT = millis();
  Serial.print("Hinweis Zeitmessung: "); Serial.println(h);
}
// Eine einzelne verpasste Murmel ist nur ein Hinweis (Sensor kann eine uebersehen oder ein Rumpeln mitzaehlen).
// Erst wenn MESS_FEHLER_MAX hintereinander fehlen und dazwischen keine unten ankommt, ist es eine Stoerung.
const int MESS_FEHLER_MAX = 3;
int messFehler = 0;
void messStoerungSetzen(const String& g) {
  if (++messFehler < MESS_FEHLER_MAX) { messHinweisSetzen(g); return; }
  if (!messStoerung.length()) messStoerung = g;
  Serial.print("STOERUNG: "); Serial.println(g);
}
void messQuittieren() {
  messStoerung = ""; messHinweis = ""; n1 = n2 = 0; messFehler = 0;
  Serial.println("Zeitmessung: Stoerung quittiert");
}
void messZeitAusgeben(const char* was, uint32_t ms, int mm) {
  Serial.print(was); Serial.print(ms / 1000.0f, 3); Serial.print(" s");
  if (mm > 0 && ms > 0) { Serial.print(", "); Serial.print((float)mm / ms * 3.6f, 1); Serial.print(" km/h"); }
  Serial.println();
}

// Freigabe einer gemeldeten Murmel an der Stoppstelle: Weg 1 startet
void messStart() { qRein(q1, n1, millis()); }

// Murmel an der Lichtschranke (t = Zeitpunkt aus dem Timer-Interrupt): Weg 2 startet
void messLs(unsigned long t) { qRein(q2, n2, t); }

// Wie gut passt eine Ankunft nach "dauer" ms zu einem Weg? Kleiner = besser.
// Mit bekanntem Schnitt: Abstand dazu, sonst die Dauer selbst (die aelteste Murmel kommt zuerst).
unsigned long messAbweichung(unsigned long dauer, uint32_t n, uint32_t summe) {
  if (!n) return dauer;
  unsigned long schnitt = summe / n;
  return dauer > schnitt ? dauer - schnitt : schnitt - dauer;
}

// Murmel am Shock-Sensor unten: gehoert zur aeltesten Murmel des Wegs, der zeitlich besser passt
void messUnten(unsigned long t) {
  messFehler = 0;
  bool w1 = n1 > 0 && t >= q1[0], w2 = n2 > 0 && t >= q2[0];
  if (w1 && w2) {
    bool beideBekannt = m1N && m2N;
    unsigned long a1 = beideBekannt ? messAbweichung(t - q1[0], m1N, m1Summe) : t - q1[0];
    unsigned long a2 = beideBekannt ? messAbweichung(t - q2[0], m2N, m2Summe) : t - q2[0];
    if (a1 <= a2) w2 = false; else w1 = false;
  }
  if (w1) {
    m1Letzte = t - qRaus(q1, n1); m1N++; m1Summe += m1Letzte; letzteAnkunft2 = t;
    messZeitAusgeben("Weg 1, Shock oben -> unten: ", m1Letzte, STRECKE1_MM);
  } else if (w2) {
    m2Letzte = t - qRaus(q2, n2); m2N++; m2Summe += m2Letzte; letzteAnkunft2 = t;
    messZeitAusgeben("Weg 2, Lichtschranke -> unten: ", m2Letzte, STRECKE2_MM);
  } else if (t - letzteAnkunft2 > 2000) {   // kurz nach einer Ankunft: Nachhuepfen, kein Hinweis
    messHinweisSetzen("Murmel unten (A8) angekommen, die weder oben (A6) noch an der Lichtschranke (A7) erkannt wurde");
  }
}

void messUpdate() {
  if (stossPruefen(stoss2Flanken, s2Gesehen, s2BurstF, s2BurstT, s2Burst, s2Zeit, S2_EMPF, S2_SPERR_MS)) {
    unsigned long t = stoss2T;
    if (millis() - t > 1000) t = millis();
    Serial.println("Shock unten: Murmel angekommen");
    messUnten(t);
  }
  unsigned long grenze = (unsigned long)MESS_TIMEOUT_S * 1000UL;
  if (n1 > 0 && millis() - q1[0] > grenze) {
    qRaus(q1, n1);
    messStoerungSetzen("Murmel oben (A6) freigegeben, aber nach " + String(MESS_TIMEOUT_S) + " s nicht unten (A8) angekommen");
  }
  if (n2 > 0 && millis() - q2[0] > grenze) {
    qRaus(q2, n2);
    messStoerungSetzen("Murmel durch die Lichtschranke (A7), aber nach " + String(MESS_TIMEOUT_S) + " s nicht unten (A8) angekommen");
  }
  if (messHinweis.length() && millis() - messHinweisT > 60000) messHinweis = "";
}

// ---------- Lichtschranke an A7: zaehlt durchrollende Murmeln ----------
// Ruhepegel (Strahl frei) wird beim Start eingelernt, egal ob das Modul bei Unterbrechung HIGH oder LOW meldet.
// Gezaehlt wird, sobald der Strahl unterbrochen wird (nach LS_FILTER_MS stabil) - eine haengende Murmel zaehlt
// also genau einmal. Bleibt der Strahl laenger als LS_BLOCK_MS unterbrochen, meldet der Status "blockiert".
gpio_t lsGpio;
mbed::Ticker lsTick;
volatile bool lsRuhe = true;            // Rohpegel bei freiem Strahl
volatile bool lsUnterbrochen = false;   // gefilterter Zustand
volatile uint32_t lsZaehler = 0;        // Murmeln seit Neustart (bzw. seit 'z')
volatile uint32_t lsStoer = 0;          // ausgefilterte kurze Spitzen (Diagnose: viele = Kabel/Versorgung pruefen)
volatile uint32_t lsSeit = 0;           // millis() beim letzten Zustandswechsel
volatile uint32_t lsLetzte = 0;         // millis() der letzten gezaehlten Murmel
volatile uint32_t lsDauer = 0;          // so lange war der Strahl bei der letzten Murmel unterbrochen (ms)
volatile uint32_t lsZeiten[8];          // Zeitpunkt (millis) der letzten 8 Murmeln, Index = Zaehlerstand & 7
volatile uint16_t lsStabil = 0;         // Abtastungen in Folge mit neuem Pegel
volatile uint16_t lsFilterTicks = 8;
const unsigned long LS_BLOCK_MS = 3000;
uint32_t lsGemeldet = 0;

void lsIsr() {                          // alle 250 us
  bool unterbr = gpio_read(&lsGpio) != lsRuhe;
  if (unterbr == lsUnterbrochen) { if (lsStabil) lsStoer++; lsStabil = 0; return; }
  if (++lsStabil < lsFilterTicks) return;
  lsStabil = 0;
  uint32_t jetzt = millis();
  lsUnterbrochen = unterbr;
  if (unterbr) {
    if (jetzt - lsLetzte >= (uint32_t)LS_SPERR_MS || lsZaehler == 0) { lsZaehler++; lsLetzte = jetzt; lsZeiten[lsZaehler & 7] = jetzt; }
  } else {
    lsDauer = jetzt - lsSeit;
  }
  lsSeit = jetzt;
}

// Ruhepegel einlernen: 50 ms lang messen, der haeufigere Pegel gilt als "frei"
void lsEinlernen() {
  int hoch = 0;
  for (int i = 0; i < 50; i++) { hoch += gpio_read(&lsGpio); delay(1); }
  core_util_critical_section_enter();
  lsRuhe = hoch >= 25; lsUnterbrochen = false; lsStabil = 0; lsSeit = millis();
  core_util_critical_section_exit();
  Serial.print("Lichtschranke A7: frei = "); Serial.print(lsRuhe ? "HIGH" : "LOW");
  Serial.println(hoch > 2 && hoch < 48 ? " (Pegel wackelt - Strahl/Verkabelung pruefen)" : "");
}

void lsSetup() {
  gpio_init_in_ex(&lsGpio, digitalPinToPinName(LICHTSCHRANKE), PullUp);   // Pull-up schadet bei Push-Pull-Ausgang nicht
  lsEinlernen();
  lsTick.attach(&lsIsr, std::chrono::microseconds(250));
}

bool lsBlockiert() { return lsUnterbrochen && millis() - lsSeit > LS_BLOCK_MS; }

void lsUpdate() {
  lsFilterTicks = max(1, LS_FILTER_MS * 4);
  uint32_t z = lsZaehler;
  if (z != lsGemeldet) {
    if (z > lsGemeldet) {
      letzteKugelT = millis(); stau = false;                         // Murmel unterwegs -> kein Stau
      Serial.print("Murmel Lichtschranke, Zaehler "); Serial.println(z);
      for (uint32_t i = max(lsGemeldet + 1, z > 7 ? z - 7 : 1); i <= z; i++) messLs(lsZeiten[i & 7]);
    }
    lsGemeldet = z;
  }
  static bool blockGemeldet = false;
  bool b = lsBlockiert();
  if (b != blockGemeldet) {
    blockGemeldet = b;
    Serial.println(b ? "Lichtschranke blockiert (Murmel haengt? Sonst 'k' = neu einlernen)" : "Lichtschranke wieder frei");
  }
}

// ---------- Sprechtaste und Mikrofon ----------
// Das Mikrofon an A7 wird per DMA mit 64 kHz gelesen (Arduino_AdvancedAnalog), je 4 Messwerte werden
// gemittelt -> 16 kHz (die Rate, mit der Whisper arbeitet) mit weniger Rauschen. Gespeichert wird mit
// 16 Bit im externen SDRAM des Giga (max. 20 s), damit nichts uebersteuert oder zu grob wird.
// Beim Loslassen der Sprechtaste geht die Aufnahme per HTTPS an den Server (jl-parcours): dort
// Spracherkennung und Claude. Das M5 fragt den Server selbst nach dem neuesten Auftrag.
AdvancedADC mikro(MIKROFON);
bool mikroAn = false, sprechen = false;
int MIC_GAIN = 4;                                  // 4 = unveraendert (12 Bit auf 16 Bit), groesser = lauter
int micPP = 0, micMitte = 0;
float micDc = 2048;                                // laufender Mittelwert (Gleichanteil)
int micMin = 4095, micMax = 0; unsigned long micT = 0, micSum = 0, micN = 0;
const uint32_t MIC_RATE = 16000;
const uint32_t AUDIO_MAX = 20UL * MIC_RATE;      // hoechstens 20 s
int16_t* aufnahme = nullptr;                       // im SDRAM (640 KB)
uint32_t audioGesamt = 0;
int mittelSumme = 0, mittelN = 0;                  // 4 Messwerte zu einem Sample mitteln
int STIMME_GIGA = 1;                               // 1 = Giga schickt seine Aufnahme; 0 = macht die Mac-App (mac/)
const char* postFormat = "";                       // Header X-P1-Format beim Hochladen (in Web.ino gesendet)
String p1Token = "";                               // Zugang zum Server, kommt vom M5 per MQTT (steht nicht im Repo)
const char* P1_STIMME_URL = "https://minime.love66.app/p1/stimme";
String claudeOk = "";                              // "<job>:ja" / "<job>:nein" vom M5, wird per HTTPS an den Server gegeben

extern bool wlanOk;                               // Web.ino
void claudeOkSenden() {
  if (!claudeOk.length() || !wlanOk) return;
  String t = claudeOk; claudeOk = "";
  int k = t.indexOf(':');
  if (k != 12 || p1Token.length() < 24) return;
  String job = t.substring(0, k), was = t.substring(k + 1) == "ja" ? "ja" : "nein";
  String antwort;
  int code = httpsSenden((String("https://minime.love66.app/p1/job/") + job + "/" + was).c_str(), (const uint8_t*)"", 0, antwort);
  Serial.print("Claude "); Serial.print(was); Serial.print(": "); Serial.print(code); Serial.print(" "); Serial.println(antwort.substring(0, 80));
}

void mikroSetup() {
  mikroAn = false;                                 // Mikrofon ausgebaut, A7 gehoert der Lichtschranke
  Serial.println("Mikrofon: ausgebaut (A7 = Lichtschranke)");
  return;
  SDRAM.begin();
  aufnahme = (int16_t*)SDRAM.malloc(AUDIO_MAX * sizeof(int16_t));
  mikroAn = aufnahme && mikro.begin(AN_RESOLUTION_12, MIC_RATE * 4, 512, 64);   // Puffer fuer 0,5 s
  Serial.println(mikroAn ? "Mikrofon A7: 64 kHz, gemittelt auf 16 kHz / 16 Bit" : "Mikrofon A7: startet nicht (ADC oder SDRAM)");
}

void sprechtasteUpdate() {
  gedrueckt(tL);                                   // Entprellung weiterlaufen lassen
  bool g = tL.zustand != tL.ruhe;
  if (g && !sprechen) {
    sprechen = true; audioGesamt = 0; mittelSumme = 0; mittelN = 0;
    Serial.println("Sprechtaste gedrueckt");
  }
  if (mikroAn) {
    while (mikro.available()) {
      SampleBuffer buf = mikro.read();
      for (size_t i = 0; i < buf.size(); i++) {
        int v = buf[i];
        micMin = min(micMin, v); micMax = max(micMax, v); micSum += v; micN++;
        mittelSumme += v;
        if (++mittelN < 4) continue;
        float m = mittelSumme / 4.0f; mittelSumme = 0; mittelN = 0;
        micDc += (m - micDc) * 0.0005f;
        if (sprechen && audioGesamt < AUDIO_MAX) {
          int s = (int)((m - micDc) * 4 * MIC_GAIN);
          aufnahme[audioGesamt++] = (int16_t)constrain(s, -32767, 32767);
        }
      }
      buf.release();
    }
  }
  if (!g && sprechen) {
    sprechen = false;
    Serial.print("Sprechtaste losgelassen, "); Serial.print(audioGesamt / (float)MIC_RATE, 1); Serial.println(" s Audio");
    stimmeSenden();
  }
  if (millis() - micT >= 200) {                    // Pegel fuers Dashboard (auf 10 Bit skaliert wie vorher)
    micT = millis(); micPP = (micMax - micMin) >> 2; micMitte = micN ? (micSum / micN) >> 2 : 0;
    micMin = 4095; micMax = 0; micSum = 0; micN = 0;
  }
}

// Aufnahme an den Server
void stimmeSenden() {
  if (!STIMME_GIGA) return;                        // die Mac-App nimmt auf und sendet
  if (audioGesamt < MIC_RATE / 3) { Serial.println("Sprachauftrag: zu kurz gesprochen"); return; }
  if (p1Token.length() < 24) { Serial.println("Sprachauftrag: kein Server-Zugang (Token kommt vom M5)"); return; }
  String antwort;
  postFormat = "s16le-16000";
  int code = httpsSenden(P1_STIMME_URL, (const uint8_t*)aufnahme, audioGesamt * sizeof(int16_t), antwort);
  postFormat = "";
  int i = antwort.indexOf("\"id\"");
  int a = i >= 0 ? antwort.indexOf('"', antwort.indexOf(':', i) + 1) : -1;
  int e = a >= 0 ? antwort.indexOf('"', a + 1) : -1;
  if (code == 200 && a >= 0 && e > a) {
    String id = antwort.substring(a + 1, e);
    Serial.print("Sprachauftrag "); Serial.println(id);
  } else {
    Serial.print("Sprachauftrag fehlgeschlagen: "); Serial.print(code); Serial.print(" "); Serial.println(antwort.substring(0, 120));
  }
}

// Stoerung Kugelstau: Aufzug laeuft, Sensor aktiv, aber zu lange keine Kugel
void stauUpdate() {
  if (!aufzugAn || !SENSOR_AN || STAU_S <= 0) { stau = false; letzteKugelT = millis(); return; }
  if (!stau && millis() - letzteKugelT > (unsigned long)STAU_S * 1000UL) {
    stau = true;
    Serial.print("STOERUNG: Kugelstau, seit "); Serial.print(STAU_S); Serial.println(" s keine Kugel");
  }
}
unsigned long laufSekunden() { return (laufMs + (aufzugAn ? millis() - laufSeit : 0)) / 1000; }

// Eine Kugel freigeben: kurz auf, stoppUpdate macht wieder zu.
// Automatik (manuell = false): nur, wenn der Sensor eine Kugel sieht. Von Hand (Dashboard, 's'): immer.
bool freigeben(bool manuell) {
  if (stoppOffen) return true;
  if (!manuell && SENSOR_AN) {
    if (!kugelDa) return false;                   // nur oeffnen, wenn wirklich eine Kugel gemeldet ist
    if (SENSOR_TYP == 1 && millis() - kugelAnT < SHOCK_RUHE_MS) return false;   // Shock: Kugel erst zur Ruhe kommen lassen
  }
  if (!SENSOR_AN) kugelZaehler++;                 // ohne Sensor: Freigaben zaehlen
  if (SENSOR_AN && kugelDa) messStart();          // gemeldete Murmel faehrt los -> Zeit Weg 1 laeuft
  if (SENSOR_TYP == 1) kugelDa = false;            // Shock: die gemeldete Kugel ist damit weg
  setStopp(true);
  return true;
}

void stoppUpdate() {
  unsigned long dt = millis() - stoppZeit;
  if (stoppOffen) {
    // zu, sobald die Kugel durch ist (mit Sensor) oder spaetestens nach STOPP_OFFEN_MS
    bool durch = SENSOR_AN && SENSOR_TYP == 0 && !kugelDa && kugelWeg > stoppZeit && millis() - kugelWeg >= (unsigned long)STOPP_NACHLAUF_MS;
    if (durch || dt >= (unsigned long)STOPP_OFFEN_MS) setStopp(false);
  } else if (STOPP_AUTOMATIK && aufzugAn && dt >= (unsigned long)STOPP_INTERVALL_MS) {
    if (!freigeben(false)) stoppZeit = millis() - STOPP_INTERVALL_MS + 300;   // keine Kugel: gleich nochmal schauen
  }
}

void status() {
  Serial.print("Aufzug=");   Serial.print(aufzugAn ? "an" : "aus");
  Serial.print(" Weiche=");  Serial.print(weiche.stellung1 ? 1 : 2);
  Serial.print(" Hebel=");   Serial.print(hebel.stellung1 ? 1 : 2);
  Serial.print(" Stopp=");   Serial.print(stoppOffen ? "offen" : "zu");
  Serial.print(" LEDs=");    Serial.println(ledsAn ? "an" : "aus");
  Serial.print("Lichtschranke A7: "); Serial.print(lsZaehler); Serial.print(" Murmeln, ");
  Serial.print(lsBlockiert() ? "blockiert" : lsUnterbrochen ? "unterbrochen" : "frei");
  Serial.print(", Pegel="); Serial.print(gpio_read(&lsGpio)); Serial.print(" (frei="); Serial.print(lsRuhe ? 1 : 0);
  Serial.print("), letzte Unterbrechung "); Serial.print(lsDauer); Serial.print(" ms, Stoerspitzen "); Serial.println(lsStoer);
  Serial.print("Shock unten A8: Wert "); Serial.print(a8Wert); Serial.print("/1023, Flanken "); Serial.println(stoss2Flanken);
  Serial.print("Zeitmessung: unterwegs "); Serial.print(n1); Serial.print(" + "); Serial.print(n2);
  Serial.print(", Messungen "); Serial.print(m1N); Serial.print(" / "); Serial.print(m2N);
  Serial.print(messStoerung.length() ? ", STOERUNG: " : ""); Serial.println(messStoerung);
}

void tasterRoh() {
  Serial.print("T_L(A5) dig="); Serial.print(digitalRead(TASTER_L));
  Serial.print("  T_M(A4) dig="); Serial.print(digitalRead(TASTER_M));
  Serial.print("  T_R(A3) dig="); Serial.print(digitalRead(TASTER_R));
  Serial.println("   (1 = losgelassen, 0 = gedrueckt)");
}

// alle Analogeingaenge ausgeben (Diagnose)
void scanAnalog() {
  const int pins[] = {A0, A1, A2, A3, A4, A5, A6, A7};
  for (int i = 0; i < 8; i++) {
    Serial.print("A"); Serial.print(i); Serial.print("=");
    Serial.print(analogRead(pins[i])); Serial.print(" ");
  }
  Serial.print("A8=");  Serial.print(a8Wert);    // A8/A9 haengen an ADC3, den der Timer fuer den Shock unten nutzt
  Serial.print(" A10="); Serial.print(analogRead(A10));
  Serial.print(" A11="); Serial.println(analogRead(A11));
  pinMode(TASTER_L, INPUT_PULLUP); pinMode(TASTER_M, INPUT_PULLUP); pinMode(TASTER_R, INPUT_PULLUP);
  for (int i = 0; i < N_SENSOR; i++) pinMode(SENSOR_PINS[i], INPUT_PULLUP);
  gpio_init_in_ex(&lsGpio, digitalPinToPinName(LICHTSCHRANKE), PullUp);   // analogRead hat A7 auf Analog umgestellt
}

// Servo-Test ('v'): langsam ganz auf und zu fahren, damit man sieht, ob er ueberhaupt reagiert
void servoTest() {
  servoBuchse();
  Serial.print("Servo-Test an D"); Serial.print(servoPin); Serial.println(": 0 -> 180 -> Ruhestellung");
  for (int w = 0; w <= 180; w += 5) { servoSchreiben(w); delay(25); }
  delay(400);
  for (int w = 180; w >= 0; w -= 5) { servoSchreiben(w); delay(25); }
  delay(400);
  servoWinkel(stoppOffen ? STOPP_AUF : STOPP_ZU);
  delay(100);
  servoMessen();
  Serial.print("Servo-Test fertig. Puls am Pin: "); Serial.print(servoPuls); Serial.println(" us (gut: 500..2500, 0 = dauernd LOW, -1 = dauernd HIGH)");
}

// alle Motoren aus (z. B. wenn das M5 wegfaellt); Weihnachtsmodus laeuft weiter
void motorenStopp() {
  setAufzug(false);
  motor(WEICHE_A, WEICHE_B, 0); weiche.aktiv = false;
  motor(HEBEL_A, HEBEL_B, 0);   hebel.aktiv = false;
  setStopp(false);
}
// alles aus (Not-Aus, vor einem Update): auch Musik und Weihnachtsbaum
void allesStopp() {
  motorenStopp();
  musikAus();
  setBaum(false);
}

// ---------- Lautsprecher / Weihnachtsmodus ----------
// Das Lied wird im Dashboard hochgeladen (dort aus MP3 umgewandelt) und liegt als
// 8 kHz / 8 Bit / mono Rohdaten im Flash (/fs/lied.raw) - nicht in der Firmware und nicht im Repo.
// Abspielen: Ticker mit 8 kHz setzt das Tastverhaeltnis einer 31-kHz-PWM auf D13.
extern bool otaBereit;        // Flash-Speicher eingebunden (Web.ino)
const char* LIED_DATEI = "/fs/lied.raw";
const int AUDIO_RATE = 8000;
int LAUTSTAERKE = 100;          // 0..100 %
int VERSTAERKUNG = 5;           // 1..10: hebt leise Stellen an (Kompressor), Spitzen werden weich begrenzt
bool weihnacht = false;         // Weihnachtsmodus mit Musik an (wer spielt, entscheidet tonUpdate)
bool gigaTon = false;           // Musik laeuft gerade ueber die Lautsprecher der Anlage
extern bool m5Aktiv;            // WebMqtt.ino
uint32_t liedBytes = 0;
mbed::PwmOut* audioPwm = nullptr;
mbed::PwmOut* audioPwm2 = nullptr;
mbed::Ticker audioTick;
FILE* liedDatei = nullptr;
const uint32_t ABUF = 8192;     // ca. 1 s Puffer
volatile uint8_t abuf[ABUF];
volatile uint32_t aLesen = 0, aSchreiben = 0;
volatile float aLaut = 0;
uint8_t aKurve[256];            // Kennlinie: Rohwert -> Ausgang (weiche Begrenzung)
int aKurveFuer = -1;

void kurveBauen() {
  float g = max(1, VERSTAERKUNG), n = tanhf(g);
  for (int i = 0; i < 256; i++) {
    float x = (i - 128) / 128.0f;
    float y = g <= 1 ? x : tanhf(g * x) / n;
    aKurve[i] = (uint8_t)constrain((int)lroundf(128 + y * 127), 0, 255);
  }
  aKurveFuer = VERSTAERKUNG;
}

void audioIsr() {
  float v = 0;
  if (aLesen != aSchreiben) { v = aKurve[abuf[aLesen % ABUF]] / 255.0f * aLaut; aLesen++; }
  audioPwm->write(v); audioPwm2->write(v);
}

void lautsprecherStill() {
  audioTick.detach();
  if (audioPwm) {                       // Timer-Takt fuer evtl. mitbenutzende Motor-Pins zuruecksetzen (analogWrite: 2 ms)
    audioPwm->write(0); audioPwm->period_ms(2);
    delete audioPwm; audioPwm = nullptr;
  }
  if (audioPwm2) { audioPwm2->write(0); audioPwm2->period_ms(2); delete audioPwm2; audioPwm2 = nullptr; }
  pinMode(LAUTSPR_A, OUTPUT); digitalWrite(LAUTSPR_A, LOW);
  pinMode(LAUTSPR_M6, OUTPUT); digitalWrite(LAUTSPR_M6, LOW);
  pinMode(LAUTSPR_M6_GND, OUTPUT); digitalWrite(LAUTSPR_M6_GND, LOW);
}

void gigaTonStopp() {
  gigaTon = false;
  lautsprecherStill();
  if (liedDatei) { fclose(liedDatei); liedDatei = nullptr; }
}
void musikAus() {
  if (weihnacht) Serial.println("Weihnachtsmodus AUS");
  weihnacht = false;
  gigaTonStopp();
}
bool musikLaeuft() { return weihnacht; }

void liedPruefen() {
  FILE* f = fopen(LIED_DATEI, "rb");
  liedBytes = 0;
  if (f) { fseek(f, 0, SEEK_END); liedBytes = ftell(f); fclose(f); }
}

bool setWeihnacht(bool an) {
  setBaum(an);
  if (!an) { musikAus(); return true; }
  if (!otaBereit || liedBytes == 0) { Serial.println("Weihnachtsmodus: nur Baum, fuer Musik erst ein Lied im Dashboard hochladen"); return true; }
  weihnacht = true;
  Serial.println("Weihnachtsmodus AN");
  tonUpdate();
  return true;
}

// Spielt das M5 (verbunden und kann Ton), schweigt die Anlage; sonst spielt die Anlage selbst.
bool m5Spielt() { return m5Aktiv && m5Ton; }
void tonUpdate() {
  bool soll = weihnacht && !m5Spielt();
  if (soll && !gigaTon) { Serial.println("Musik ueber die Anlage"); if (!gigaTonStart()) musikAus(); }
  if (!soll && gigaTon) { Serial.println("Musik ueber das M5"); gigaTonStopp(); }
}

bool gigaTonStart() {
  liedDatei = fopen(LIED_DATEI, "rb");
  if (!liedDatei) return false;
  if (!audioPwm) { audioPwm = new mbed::PwmOut(digitalPinToPinName(LAUTSPR_A)); audioPwm->period_us(32); }
  if (!audioPwm2) { audioPwm2 = new mbed::PwmOut(digitalPinToPinName(LAUTSPR_M6)); audioPwm2->period_us(32); }
  digitalWrite(LAUTSPR_M6_GND, LOW);
  audioPwm->write(0); audioPwm2->write(0);
  kurveBauen();
  aLesen = aSchreiben = 0;
  gigaTon = true;
  musikUpdate();                                   // Puffer vorfuellen
  audioTick.attach(&audioIsr, std::chrono::microseconds(1000000 / AUDIO_RATE));
  return true;
}

// Lied-Stueck fuer das M5 (GET /liedteil?ab=..&n=..), mit derselben Kennlinie wie auf der Anlage
size_t liedTeil(uint32_t ab, uint8_t* puf, size_t n) {
  if (!otaBereit || ab >= liedBytes) return 0;
  if (aKurveFuer != VERSTAERKUNG) kurveBauen();
  FILE* f = fopen(LIED_DATEI, "rb");
  if (!f) return 0;
  fseek(f, ab, SEEK_SET);
  size_t r = fread(puf, 1, n, f);
  fclose(f);
  for (size_t i = 0; i < r; i++) puf[i] = aKurve[puf[i]];
  return r;
}

// im loop: Puffer aus der Datei nachfuellen, am Ende von vorn
void musikUpdate() {
  tonUpdate();
  if (!gigaTon || !liedDatei) return;
  aLaut = LAUTSTAERKE / 100.0f;
  if (aKurveFuer != VERSTAERKUNG) kurveBauen();
  uint8_t tmp[512];
  while (ABUF - (aSchreiben - aLesen) > sizeof(tmp)) {
    size_t n = fread(tmp, 1, sizeof(tmp), liedDatei);
    if (n == 0) { fseek(liedDatei, 0, SEEK_SET); n = fread(tmp, 1, sizeof(tmp), liedDatei); if (n == 0) return; }
    for (size_t i = 0; i < n; i++) abuf[(aSchreiben + i) % ABUF] = tmp[i];
    aSchreiben += n;
  }
}

// ein Befehl - gemeinsam fuer seriellen Monitor und Weboberflaeche
bool befehl(char c) {
  bedient();                                       // verschiebt ein wartendes Auto-Update
  switch (c) {
    case 'a': setAufzug(!aufzugAn); return true;
    case 'w': umschalten(weiche);   return true;
    case 'h': umschalten(hebel);    return true;
    case 's': freigeben(true);      return true;
    case 'l': setLeds(!ledsAn);     return true;
    case 'x': allesStopp(); notAus = true; Serial.println("NOT-AUS"); return true;
    case 't': tasterRoh();          return true;
    case '?': status(); webStatusSeriell(); return true;
    case 'n': wlanScan();           return true;
    case 'g': githubDiagnose();     return true;
    case 'u': githubUpdateAnfordern(); return true;
    case 'p': scanAnalog();         return true;
    case 'm': live = !live;         return true;
    case 'v': servoTest();          return true;
    case 'j': return setWeihnacht(!(weihnacht || baumAn));
    case 'k': lsEinlernen();        return true;
    case 'z': lsZaehler = 0; lsGemeldet = 0; Serial.println("Murmelzaehler auf 0"); return true;
    case 'q': quittieren();         return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  motor(AUFZUG_A, AUFZUG_B, 0);
  motor(WEICHE_A, WEICHE_B, 0);
  motor(HEBEL_A, HEBEL_B, 0);
  stopp.attach(SERVO_STOPP);
  pinMode(BAUM_RELAIS, OUTPUT);
  setBaum(false);
  servoWinkel(STOPP_ZU);
  setLeds(true);

  // aktuellen Tasterzustand uebernehmen, damit beim Start nichts ausloest
  tasterInit(tL);
  tasterInit(tM);
  tasterInit(tR);
  zusatzStromSetzen();
  for (int i = 0; i < N_SENSOR; i++) pinMode(SENSOR_PINS[i], INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(SENSOR_PINS[0]), stossIsr, CHANGE);
  pinMode(LAUTSPR_A, OUTPUT); lautsprecherStill();
  lsSetup();
  a8Setup();

  Serial.println("Parcours 1 bereit.");
  Serial.println("a=Aufzug w=Stellweiche h=Weichenhebel s=Stoppstelle l=LEDs");
  Serial.println("x=alles stoppen t=Taster m=Taster live p=alle Analogpins ?=Status");

  webSetup();
  mqttSetup();
  mikroSetup();
  liedPruefen();
  einstLaden();   // gespeicherte Einstellungen aus dem Flash (braucht den in webSetup eingebundenen Speicher)
}

void loop() {
  if (Serial.available()) befehl(Serial.read());

  if (gedrueckt(tM)) { Serial.println("Taster MITTE"); setAufzug(!aufzugAn); }
  sprechtasteUpdate();
  claudeOkSenden();
  if (gedrueckt(tR)) { Serial.println("Taster RECHTS"); quittieren(); }

  stellUpdate(weiche);
  stellUpdate(hebel);
  sensorUpdate();
  lsUpdate();
  messUpdate();
  musikUpdate();
  stoppUpdate();
  servoUpdate();
  ledUpdate();

  if (live && millis() - liveZeit >= 300) { liveZeit = millis(); tasterRoh(); }

  unsigned long t0 = millis();
  wlanUpdate();
  webLoop();
  unsigned long t1 = millis();
  mqttLoop();
  unsigned long t2 = millis();
  stauUpdate();
  dWebA = max(dWebA, t1 - t0); dMqttA = max(dMqttA, t2 - t1);
  if (millis() - dT > 3000) { dT = millis(); dWeb = dWebA; dMqtt = dMqttA; dRest = dRestA; dWebA = dMqttA = dRestA = 0; }
}

// ---------- Weihnachtsmodus: Lied ueber den Lautsprecher des M5 ----------
// Der Giga entscheidet, wer spielt (Status "ton"): Ist das M5 verbunden, schweigt die Anlage und
// das M5 holt sich das Lied stueckweise per HTTP vom Giga (/liedteil) und spielt es auf Kanal 1.
// Faellt das M5 weg, spielt der Giga wieder selbst. Rohdaten: 8 kHz, 8 Bit, mono, vorzeichenlos.

const int MUSIK_STUECK = 8192;   // ca. 1 s Musik je Abruf; 3 Puffer nur waehrend der Musik belegt

int liedHolen(uint32_t ip, uint32_t ab, uint8_t* puf, int n) {
  WiFiClient cli; HTTPClient h;
  h.setReuse(false); h.setTimeout(3000);
  if (!h.begin(cli, "http://" + IPAddress(ip).toString() + "/liedteil?ab=" + String(ab) + "&n=" + String(n))) return -1;
  int r = -1;
  if (h.GET() == 200) {
    int soll = min(h.getSize(), n);
    WiFiClient* s = h.getStreamPtr();
    r = 0; unsigned long t0 = millis();
    while (r < soll && millis() - t0 < 3000) {
      int a = s->available();
      if (a > 0) r += s->readBytes(puf + r, min(a, soll - r));
      else vTaskDelay(1);
    }
  }
  h.end(); cli.stop();
  return r;
}

void musikTask(void*) {
  uint8_t* puf[3] = {nullptr, nullptr, nullptr};
  int k = 0; uint32_t pos = 0;
  for (;;) {
    uint32_t gesamt = mLiedB, ip = mGigaIp;
    if (!mSpielen || gesamt == 0 || ip == 0 || WiFi.status() != WL_CONNECTED) {
      if (puf[0]) {                                   // Musik aus: anhalten und Speicher wieder freigeben
        M5.Speaker.stop(1);
        while (M5.Speaker.isPlaying(1)) vTaskDelay(pdMS_TO_TICKS(5));
        for (auto& p : puf) { free(p); p = nullptr; }
      }
      pos = 0; vTaskDelay(pdMS_TO_TICKS(200)); continue;
    }
    if (!puf[0]) {
      for (auto& p : puf) p = (uint8_t*)malloc(MUSIK_STUECK);
      if (!puf[0] || !puf[1] || !puf[2]) { for (auto& p : puf) { free(p); p = nullptr; } vTaskDelay(pdMS_TO_TICKS(2000)); continue; }
      k = 0;
    }
    if (pos >= gesamt) pos = 0;                       // am Ende von vorn
    int r = liedHolen(ip, pos, puf[k], (int)min((uint32_t)MUSIK_STUECK, gesamt - pos));
    if (r <= 0) { vTaskDelay(pdMS_TO_TICKS(300)); continue; }
    while (M5.Speaker.isPlaying(1) == 2 && mSpielen) vTaskDelay(pdMS_TO_TICKS(10));   // Warteschlange voll
    if (!mSpielen) continue;
    M5.Speaker.setChannelVolume(1, mLaut);
    M5.Speaker.playRaw(puf[k], r, 8000, false, 1, 1, false);
    pos += r; k = (k + 1) % 3;
  }
}

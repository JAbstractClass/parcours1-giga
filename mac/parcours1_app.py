#!/usr/bin/env python3
# ---------------------------------------------------------------------------
# Parcours 1 - Mac-App: Dashboard im eigenen Fenster. Wird an der Anlage die Sprechtaste
# (linker Taster) gehalten, nimmt die App ueber das Mikrofon des Macs auf und schickt die
# Aufnahme beim Loslassen an den Server (jl-parcours) - genau wie es sonst der Giga tut.
# Solange die App laeuft, schickt der Giga seine eigene Aufnahme nicht (Einstellung stimme_giga=0).
#
# Sprechtaste erkennen: Status des Giga per MQTT vom M5Stack-Broker (p1/status, Feld "sprechen"),
# ersatzweise per HTTP-Abfrage am Giga. Start: mac/app_bauen.sh baut "Parcours 1.app".
# ---------------------------------------------------------------------------
import json
import os
import re
import socket
import subprocess
import threading
import time
import urllib.error
import urllib.request

import numpy as np
import paho.mqtt.client as mqtt
import sounddevice as sd
import webview

HIER = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HIER)
STIMME_URL = "https://minime.love66.app/p1/stimme"
RATE = 16000
LOG = os.path.expanduser("~/Library/Logs/Parcours1.log")

zustand = {"giga": "172.20.10.2", "status": "", "sprechen": False, "statusZeit": 0.0}
lock = threading.Lock()


def log(*t):
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(time.strftime("%H:%M:%S ") + " ".join(str(x) for x in t) + "\n")


def token():
    """Server-Zugang: von app_bauen.sh nach ~/Library/Application Support/Parcours1/token kopiert
    (aus M5Panel/secrets.h, liegt nicht im Repo). Die App darf den Schreibtisch-Ordner nicht lesen."""
    for pfad in (os.path.expanduser("~/Library/Application Support/Parcours1/token"),
                 os.path.join(REPO, "M5Panel", "secrets.h")):
        try:
            with open(pfad, encoding="utf-8") as f:
                t = f.read()
        except OSError:
            continue
        m = re.search(r'#define\s+P1_TOKEN\s+"([^"]+)"', t)
        return m.group(1) if m else t.strip()
    return ""


def giga_url(pfad=""):
    with lock:
        return f"http://{zustand['giga']}{pfad}"


def giga_einst(k, v):
    try:
        urllib.request.urlopen(giga_url(f"/einst?k={k}&v={v}"), timeout=4).read()
        return True
    except OSError:
        return False


# ---------- Status des Giga ----------
def status_neu(text):
    try:
        d = json.loads(text)
    except ValueError:
        return
    with lock:
        zustand["status"] = text.replace("\n", "").replace("\r", "")
        zustand["sprechen"] = bool(d.get("sprechen"))
        zustand["statusZeit"] = time.time()
        if d.get("ip"):
            zustand["giga"] = d["ip"]


def broker_suchen(warten=8.0):
    u = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    u.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    try:
        u.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEPORT, 1)
    except OSError:
        pass
    u.bind(("", 47900))
    u.settimeout(warten)
    try:
        while True:
            d, a = u.recvfrom(64)
            if d.startswith(b"P1BROKER"):
                return a[0]
    except OSError:
        return None
    finally:
        u.close()


def mqtt_lauf():
    while True:
        ip = broker_suchen()
        if not ip:
            time.sleep(2)
            continue
        log("M5-Broker", ip)
        c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id=f"mac-parcours-{os.getpid()}")
        c.on_connect = lambda cl, u, f, rc, p=None: cl.subscribe("p1/status")
        c.on_message = lambda cl, u, m: status_neu(m.payload.decode("utf-8", "replace"))
        try:
            c.connect(ip, 1883, keepalive=30)
            c.loop_forever()
        except OSError as e:
            log("MQTT", e)
        time.sleep(2)


def http_lauf():
    """Ersatz, falls per MQTT nichts kommt: Giga direkt fragen."""
    while True:
        with lock:
            alt = time.time() - zustand["statusZeit"] > 1.5
        if alt:
            try:
                status_neu(urllib.request.urlopen(giga_url("/status"), timeout=2).read().decode())
            except OSError:
                pass
            time.sleep(0.25)
        else:
            time.sleep(0.5)


# ---------- Aufnahme ----------
def melden(text):
    """Kurze Mitteilung oben rechts am Mac."""
    log("Meldung:", text)
    try:
        subprocess.Popen(["osascript", "-e", 'on run a', "-e", 'display notification (item 1 of a) with title "Parcours 1" sound name "Basso"',
                          "-e", "end run", text])
    except OSError as e:
        log("Mitteilung", e)


def senden(pcm, status):
    req = urllib.request.Request(STIMME_URL, data=pcm, method="POST", headers={
        "X-P1-Token": TOKEN, "X-P1-Format": "s16le-16000", "X-P1-Status": status[:3000],
        "Content-Type": "application/octet-stream"})
    for versuch in range(3):
        try:
            with urllib.request.urlopen(req, timeout=60) as r:
                log("gesendet", len(pcm) // 2 / RATE, "s ->", r.read().decode()[:80])
            return
        except urllib.error.HTTPError as e:
            log("senden fehlgeschlagen", e)
            if e.code < 500:
                break
        except OSError as e:
            log("senden fehlgeschlagen", e)
        time.sleep(1.5)
    melden("Deine Aufnahme kam nicht bei Claude an. Bitte nochmal sprechen.")


VORLAUF_S = 1.0        # so viel vor der Tastenmeldung mitnehmen (die Meldung kommt verzoegert)
LOSLASSEN_S = 0.6      # erst wenn die Taste so lange sicher als losgelassen gemeldet wird, ist Schluss
NACHLAUF_S = 0.5       # danach noch aufnehmen, damit das Satzende nicht fehlt
MAX_S = 58             # Server und Spracherkennung nehmen gut 60 s
MIN_S = 0.35           # kuerzer gedrueckt: Tastenprellen, nicht senden


def aufnahme_lauf():
    """Das Mikrofon laeuft durchgehend in einen Rueckspeicher (VORLAUF_S). Beim Druecken wird er
    vorne angehaengt -> der Satzanfang fehlt nie. Ende nur bei sicher gemeldetem Loslassen:
    fehlender Status (MQTT-Aussetzer) zaehlt nicht als Loslassen."""
    vor = int(RATE * VORLAUF_S)
    rueck, rueckN = [], [0]
    auf = {"an": False, "teile": []}
    alock = threading.Lock()

    def cb(d, n, t, s):
        c = d[:, 0].copy()
        with alock:
            if auf["an"]:
                auf["teile"].append(c)
            rueck.append(c); rueckN[0] += len(c)
            while rueck and rueckN[0] - len(rueck[0]) >= vor:
                rueckN[0] -= len(rueck.pop(0))

    while True:
        try:
            stream = sd.InputStream(samplerate=RATE, channels=1, dtype="int16", blocksize=800, callback=cb)
            stream.start()
            break
        except Exception as e:  # noqa: BLE001
            log("Mikrofon startet nicht", e); time.sleep(3)

    start, los_seit = 0.0, None
    while True:
        with lock:
            frisch = time.time() - zustand["statusZeit"] < 2
            sprechen, status = zustand["sprechen"], zustand["status"]
        if not auf["an"]:
            if frisch and sprechen:
                with alock:
                    auf["teile"] = list(rueck); auf["an"] = True
                start, los_seit = time.time(), None
                log("Aufnahme an")
        else:
            if frisch and not sprechen:
                los_seit = los_seit or time.time()
            elif frisch and sprechen:
                los_seit = None                   # kurzer Aussetzer: weiter aufnehmen
            voll = time.time() - start > MAX_S
            # LOSLASSEN_S + NACHLAUF_S lang weiter auf die Taste schauen: kommt sie wieder, laeuft DIESELBE
            # Aufnahme weiter (sonst zerfaellt ein langer Satz in zwei Aufnahmen)
            if (los_seit and time.time() - los_seit >= LOSLASSEN_S + NACHLAUF_S) or voll:
                gedrueckt_s = (los_seit or time.time()) - start
                with alock:
                    auf["an"] = False; teile = auf["teile"]; auf["teile"] = []
                pcm = np.concatenate(teile).astype("<i2").tobytes() if teile else b""
                log("Aufnahme aus", round(len(pcm) / 2 / RATE, 1), "s")
                if gedrueckt_s < MIN_S:
                    log("nur", round(gedrueckt_s, 2), "s gedrueckt - nicht gesendet")
                elif len(pcm) >= RATE:
                    threading.Thread(target=senden, args=(pcm, status), daemon=True).start()
                los_seit = None
                if voll:
                    melden("Eine Minute ist voll. Das bisher Gesagte geht jetzt an Claude.")
                    while zustand["sprechen"]:
                        time.sleep(0.05)          # erst nach dem Loslassen wieder aufnehmen
        time.sleep(0.05)


def einst_halten():
    """Giga soll nicht selbst senden, solange die App laeuft (nach Neustart des Giga erneut setzen)."""
    while True:
        giga_einst("stimme_giga", 0)
        time.sleep(30)


PROXY_PORT = 47910
LADESEITE = """<!doctype html><meta charset="utf-8"><title>Parcours 1</title>
<body style="margin:0;height:100vh;display:grid;place-items:center;background:#07080b;color:#8a92a3;font:15px -apple-system,sans-serif">
<div>Verbinde mit der Anlage ...</div>
<script>
(async function warten(){
  try { const r = await fetch('/status', {cache:'no-store'}); if (r.ok) { location.replace('/'); return; } } catch (e) {}
  setTimeout(warten, 1000);
})();
</script>"""


def proxy_lauf():
    """Das Fenster laedt von 127.0.0.1, die App holt die Seiten beim Giga. Direkt per http:// ins
    lokale Netz laedt die Anzeige (WebKit) unter macOS nicht - das Fenster bliebe weiss."""
    from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

    class H(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, *a):
            pass

        def weiter(self, methode):
            if methode == "GET" and self.path.startswith("/status"):
                with lock:                        # frischen Status aus dem Speicher: entlastet den Giga
                    text, alter = zustand["status"], time.time() - zustand["statusZeit"]
                if text and alter < 0.6:
                    daten = text.encode()
                    self.send_response(200)
                    self.send_header("Content-Type", "application/json")
                    self.send_header("Content-Length", str(len(daten)))
                    self.send_header("Cache-Control", "no-store")
                    self.end_headers()
                    self.wfile.write(daten)
                    return
            n = int(self.headers.get("Content-Length") or 0)
            body = self.rfile.read(n) if n else None
            req = urllib.request.Request(giga_url(self.path), data=body, method=methode)
            for k in ("Content-Type",):
                if self.headers.get(k):
                    req.add_header(k, self.headers[k])
            try:
                with urllib.request.urlopen(req, timeout=10) as r:
                    daten, code, typ = r.read(), r.status, r.headers.get("Content-Type", "text/plain")
            except urllib.error.HTTPError as e:
                daten, code, typ = e.read(), e.code, e.headers.get("Content-Type", "text/plain")
            except OSError as e:
                daten, code, typ = f"Giga nicht erreichbar: {e}".encode(), 502, "text/plain; charset=utf-8"
            if code == 200 and self.path.startswith("/status"):
                status_neu(daten.decode("utf-8", "replace"))
            self.send_response(code)
            self.send_header("Content-Type", typ)
            self.send_header("Content-Length", str(len(daten)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(daten)

        def do_GET(self):
            if self.path == "/__start":               # Ladeseite: wartet, bis der Giga antwortet
                daten = LADESEITE.encode()
                self.send_response(200)
                self.send_header("Content-Type", "text/html; charset=utf-8")
                self.send_header("Content-Length", str(len(daten)))
                self.end_headers()
                self.wfile.write(daten)
                return
            self.weiter("GET")

        def do_POST(self):
            self.weiter("POST")

    ThreadingHTTPServer(("127.0.0.1", PROXY_PORT), H).serve_forever()


def main():
    global TOKEN
    TOKEN = token()
    log("Start, Token", "ok" if len(TOKEN) >= 24 else "FEHLT")
    try:                                          # Mikrofon einmal kurz oeffnen: macOS fragt dann gleich beim Start
        probe = sd.rec(int(RATE * 0.3), samplerate=RATE, channels=1, dtype="int16"); sd.wait()
        log("Mikrofon", "ok" if np.abs(probe).max() > 0 else "STUMM - Zugriff in Systemeinstellungen > Datenschutz > Mikrofon erlauben")
    except Exception as e:  # noqa: BLE001
        log("Mikrofon Fehler", e)
    for f in (mqtt_lauf, http_lauf, aufnahme_lauf, einst_halten, proxy_lauf):
        threading.Thread(target=f, daemon=True).start()
    time.sleep(0.3)
    webview.create_window("Parcours 1", f"http://127.0.0.1:{PROXY_PORT}/__start", width=1280, height=820, min_size=(420, 600))
    webview.start()
    giga_einst("stimme_giga", 1)                  # beim Beenden: Giga sendet wieder selbst
    log("Ende")


if __name__ == "__main__":
    main()

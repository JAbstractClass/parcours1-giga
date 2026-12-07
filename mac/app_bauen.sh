#!/bin/bash
# Baut "Parcours 1.app" in ~/Applications. Die App startet mac/parcours1_app.py mit uv
# (Python und Bibliotheken werden beim ersten Start automatisch geladen).
# Gebaut mit osacompile: so ist es eine echte macOS-App (ein Shell-Skript als Programmdatei
# lehnt macOS mit Fehler -10669 ab).
set -e
HIER="$(cd "$(dirname "$0")" && pwd)"
APP="$HOME/Applications/Parcours 1.app"
UV="$HOME/.local/bin/uv"
[ -x "$UV" ] || { echo "uv fehlt: curl -LsSf https://astral.sh/uv/install.sh | sh"; exit 1; }
mkdir -p "$HOME/Applications"
rm -rf "$APP"
# Programm und Server-Zugang ausserhalb des Schreibtischs ablegen (den darf die App ohne Freigabe nicht lesen)
DATEN="$HOME/Library/Application Support/Parcours1"
mkdir -p "$DATEN"
cp "$HIER/parcours1_app.py" "$DATEN/parcours1_app.py"
grep -oE '#define[[:space:]]+P1_TOKEN[[:space:]]+"[^"]+"' "$HIER/../M5Panel/secrets.h" | sed -E 's/.*"([^"]+)"/\1/' > "$DATEN/token"
chmod 600 "$DATEN/token"
[ -s "$DATEN/token" ] || { echo "P1_TOKEN fehlt in M5Panel/secrets.h"; exit 1; }
START="'$UV' run --quiet --python 3.12 --with pywebview --with sounddevice --with numpy --with paho-mqtt python '$DATEN/parcours1_app.py' >> \$HOME/Library/Logs/Parcours1.log 2>&1"
osacompile -o "$APP" -e "do shell script \"$START\""
P="$APP/Contents/Info.plist"
plutil -replace CFBundleIdentifier -string de.parcours1.dashboard "$P"
plutil -replace CFBundleName -string "Parcours 1" "$P"
plutil -replace NSMicrophoneUsageDescription -string "Parcours 1 braucht das Mikrofon fuer die Sprachsteuerung." "$P"
# nach dem Aendern der Info.plist neu signieren - mit ungueltiger Signatur verweigert macOS das Mikrofon still
codesign --force --deep -s - "$APP"
echo "gebaut: $APP"

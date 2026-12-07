#!/bin/bash
# Baut "Parcours 1.app" in ~/Applications. Die App startet mac/parcours1_app.py mit uv
# (Python und Bibliotheken werden beim ersten Start automatisch geladen).
set -e
HIER="$(cd "$(dirname "$0")" && pwd)"
APP="$HOME/Applications/Parcours 1.app"
UV="$HOME/.local/bin/uv"
[ -x "$UV" ] || { echo "uv fehlt: curl -LsSf https://astral.sh/uv/install.sh | sh"; exit 1; }
rm -rf "$APP"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
cat > "$APP/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>CFBundleName</key><string>Parcours 1</string>
  <key>CFBundleDisplayName</key><string>Parcours 1</string>
  <key>CFBundleIdentifier</key><string>de.parcours1.dashboard</string>
  <key>CFBundleExecutable</key><string>parcours1</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleVersion</key><string>1</string>
  <key>LSMinimumSystemVersion</key><string>12.0</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>NSMicrophoneUsageDescription</key><string>Parcours 1 braucht das Mikrofon fuer die Sprachsteuerung.</string>
</dict></plist>
EOF
cat > "$APP/Contents/MacOS/parcours1" <<EOF
#!/bin/bash
exec "$UV" run --quiet --python 3.12 --with pywebview --with sounddevice --with numpy --with paho-mqtt python "$HIER/parcours1_app.py"
EOF
chmod +x "$APP/Contents/MacOS/parcours1"
echo "gebaut: $APP"

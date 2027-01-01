#!/bin/bash
# Builds "File Compressor.app" on a Mac. Keep this next to gui.c and the other code.
set -e
cd "$(dirname "$0")"
APP="File Compressor.app"
mkdir -p "$APP/Contents/MacOS"
cc -O2 gui.c frequency.c huffman.c compression.c decompress.c -o "$APP/Contents/MacOS/compressor"
cat > "$APP/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key><string>File Compressor</string>
    <key>CFBundleIdentifier</key><string>local.filecompressor</string>
    <key>CFBundleExecutable</key><string>compressor</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>LSUIElement</key><true/>
</dict>
</plist>
PLIST
echo "Done. Double-click 'File Compressor' in this folder."

#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
app="$PWD/Gaienhofen Total Action VI.app/Contents"
mkdir -p "$app/MacOS" "$app/Resources" Mac/Build
cat > "$app/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0">
<dict>
<key>CFBundleIconFile</key><string>Seefahrt.icns</string>
<key>CFBundleName</key><string>Gaienhofen Total Action VI</string>
<key>CFBundleIdentifier</key><string>info.schreiber.gaienhofen-total-action</string>
<key>CFBundleVersion</key><string>3</string>
<key>CFBundleShortVersionString</key><string>1.2</string>
<key>CFBundleExecutable</key><string>Seefahrt</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>NSHighResolutionCapable</key><true/>
</dict>
</plist>
PLIST
swift Mac/Icon.swift
iconutil -c icns Mac/Build/Seefahrt.iconset -o "$app/Resources/Seefahrt.icns"
xcrun metal -std=metal3.0 -target air64-apple-macos13.0 -c Mac/See.metal -o Mac/Build/See.air
xcrun metallib Mac/Build/See.air -o "$app/Resources/See.metallib"
clang++ -mmacosx-version-min=13.0 -O3 -Wall -std=c++20 -fobjc-arc Mac/main.mm -framework Metal -framework Cocoa -framework MetalKit -framework QuartzCore -o "$app/MacOS/Seefahrt"
codesign --force --sign - "$PWD/Gaienhofen Total Action VI.app"

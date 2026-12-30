#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
build=build/release-mac
cmake -S . -B "$build" -DCMAKE_BUILD_TYPE=Release -DBUNDLE_LZ4=ON \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 "$@"
cmake --build "$build" --parallel
ctest --test-dir "$build" --output-on-failure
stage=$(mktemp -d "$build/package.XXXXXX")
trap 'rm -rf "$stage"' EXIT
app="$stage/Drops und Fussel.app"
ditto "$build/katzen.app" "$app"
ditto installer/Lizenzen "$app/Contents/Resources/Lizenzen"
"$app/Contents/MacOS/katzen" -platform offscreen --preview
macdeployqt "$app" -no-strip
test -s "$app/Contents/Resources/posen.bin"
test -s "$app/Contents/Resources/Katzen.icns"
codesign --force --deep --sign - "$app"
codesign --verify --deep --strict "$app"
zip=build/Drops-und-Fussel-macOS-arm64.zip
ditto -c -k --keepParent "$app" "$zip"
echo "$zip"

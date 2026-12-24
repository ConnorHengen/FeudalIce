#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
case "$(uname -m)" in
 arm64) preset=mac-arm64 ;;
 x86_64) preset=mac-x64 ;;
 *) echo "Unsupported Mac architecture"; exit 1 ;;
esac
cmake --preset "$preset"
cmake --build --preset "$preset" --parallel
ctest --test-dir "build/$preset" -C Release --output-on-failure
app="build/$preset/FeudalIce.app"
test -f "$app/Contents/Resources/assets/teams.json"
codesign --force --sign - "$app"
ditto -c -k --keepParent "$app" "build/FeudalIce-$preset.zip"
echo "Launch with open $app"

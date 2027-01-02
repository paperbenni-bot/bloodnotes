#!/usr/bin/env bash
# Packages the real Linux binary and libpdfium.so into a single AppImage.
# Unlike build-linux.sh's self-extracting launcher, the AppImage runtime mounts the embedded
# squashfs directly (with libpdfium.so in usr/lib and AppRun on LD_LIBRARY_PATH), so the
# AppImage foregoes the extraction launcher/cache wrapper entirely.
set -euo pipefail
umask 022
cd "$(dirname "$0")/.."

if [ ! -x build/bloodnotes-linux.real ] || [ ! -f build/libpdfium.so ]; then
  ./scripts/build-linux.sh
fi

appimagetool_bin="${APPIMAGETOOL:-}"
if [ -z "$appimagetool_bin" ]; then
  if command -v appimagetool >/dev/null 2>&1; then
    appimagetool_bin="$(command -v appimagetool)"
  else
    echo "missing appimagetool (set APPIMAGETOOL=/path/to/appimagetool or install it on PATH)" >&2
    exit 1
  fi
fi

appdir="build/AppDir"
rm -rf "$appdir"
mkdir -p "$appdir/usr/bin" "$appdir/usr/lib" \
  "$appdir/usr/share/applications" \
  "$appdir/usr/share/icons/hicolor/256x256/apps"
cp build/bloodnotes-linux.real "$appdir/usr/bin/bloodnotes"
cp build/libpdfium.so "$appdir/usr/lib/libpdfium.so"
chmod 755 "$appdir/usr/bin/bloodnotes"
chmod 644 "$appdir/usr/lib/libpdfium.so"

cat > "$appdir/AppRun" <<'EOF'
#!/bin/sh
set -eu
HERE="${APPDIR:-$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)}"
export LD_LIBRARY_PATH="$HERE/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$HERE/usr/bin/bloodnotes" "$@"
EOF
chmod 755 "$appdir/AppRun" "$appdir/usr/bin/bloodnotes"

cat > "$appdir/bloodnotes.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=Bloodnotes
Comment=Handwritten notes that live in plain files you own
Exec=bloodnotes
Icon=bloodnotes
Terminal=false
Categories=Office;
StartupWMClass=Bloodnotes
EOF
chmod 644 "$appdir/bloodnotes.desktop"
cp "$appdir/bloodnotes.desktop" "$appdir/usr/share/applications/bloodnotes.desktop"

icon_png="$appdir/bloodnotes.png"
if command -v rsvg-convert >/dev/null 2>&1; then
  rsvg-convert -w 256 -h 256 -o "$icon_png" site/public/logo.svg
elif command -v convert >/dev/null 2>&1; then
  convert -background none site/public/logo.svg -resize 256x256 "PNG32:$icon_png"
else
  echo "missing rsvg-convert or ImageMagick convert to render site/public/logo.svg" >&2
  exit 1
fi
chmod 644 "$icon_png"
cp "$icon_png" "$appdir/usr/share/icons/hicolor/256x256/apps/bloodnotes.png"

out="build/bloodnotes-linux.AppImage"
rm -f "$out"
ARCH=x86_64 "$appimagetool_bin" --no-appstream "$appdir" "$out"
chmod 755 "$out"
ls -la "$out"

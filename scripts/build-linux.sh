#!/usr/bin/env bash
# Builds the native Linux binary and stages libpdfium.so next to it. With patchelf the
# binary gets $ORIGIN as rpath so `./bloodnotes-linux-x86_64` just works; otherwise run with
# LD_LIBRARY_PATH=$PWD/build.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
BLOOD_CC="$PWD/scripts/linux-clang" blood build bnlinux.main -o build/bloodnotes-linux
pdfium_sha="7525820f9199dd6ecbb9ee3fe406be66b6dee3c7c89d122d1bdb186f4c51b05f"
pdfium_lib="${BLOOD_PKG_CACHE:-$HOME/.cache/blood/v1/pkgs}/native/$pdfium_sha/lib/libpdfium.so"
if [ ! -f "$pdfium_lib" ]; then
  echo "missing Linux PDFium library at $pdfium_lib (blood build should have fetched the Ffi archive)" >&2
  exit 1
fi
cp "$pdfium_lib" build/libpdfium.so
if command -v patchelf >/dev/null 2>&1; then
  patchelf --set-rpath '$ORIGIN' build/bloodnotes-linux
else
  echo "note: patchelf not found; run with LD_LIBRARY_PATH=$PWD/build" >&2
fi
ls -la build/bloodnotes-linux build/libpdfium.so

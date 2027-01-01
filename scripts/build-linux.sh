#!/usr/bin/env bash
# Builds the native Linux binary and wraps it with libpdfium.so into one self-contained
# executable. The launcher extracts the real binary + library into a content-addressed cache
# directory and execs it, so the downloaded file works alone (including in-app updates).
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
BLOOD_CC="$PWD/scripts/linux-clang" blood build bnlinux.main -o build/bloodnotes-linux.real
pdfium_sha="7525820f9199dd6ecbb9ee3fe406be66b6dee3c7c89d122d1bdb186f4c51b05f"
pdfium_lib="${BLOOD_PKG_CACHE:-$HOME/.cache/blood/v1/pkgs}/native/$pdfium_sha/lib/libpdfium.so"
if [ ! -f "$pdfium_lib" ]; then
  echo "missing Linux PDFium library at $pdfium_lib (blood build should have fetched the Ffi archive)" >&2
  exit 1
fi
cp "$pdfium_lib" build/libpdfium.so
if command -v patchelf >/dev/null 2>&1; then
  patchelf --set-rpath '$ORIGIN' build/bloodnotes-linux.real
else
  echo "note: patchelf not found; the embedded launcher supplies LD_LIBRARY_PATH" >&2
fi
cc_bin="${CC:-}"
if [ -z "$cc_bin" ]; then
  for candidate in clang-19 clang gcc cc; do
    if command -v "$candidate" >/dev/null 2>&1; then
      cc_bin="$candidate"
      break
    fi
  done
fi
if [ -z "$cc_bin" ]; then
  echo "missing C compiler for Linux launcher" >&2
  exit 1
fi
"$cc_bin" -O2 -std=c11 -Wall -Wextra linux/launcher.c -o build/bloodnotes-launcher
python3 scripts/pack_linux.py build/bloodnotes-launcher build/bloodnotes-linux.real build/libpdfium.so build/bloodnotes-linux
ls -la build/bloodnotes-linux build/bloodnotes-linux.real build/libpdfium.so

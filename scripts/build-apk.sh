#!/usr/bin/env bash
# Builds a signed arm64-v8a APK of Bloodnotes.
#
# Needs: blood 0.0.28 (on PATH), ANDROID_HOME with platforms;android-34 and
# build-tools;35.0.0, ANDROID_NDK_HOME (NDK r27 or newer), a JDK (javac for the
# update/storage shims, keytool for debug signing) and zip.
set -euo pipefail
cd "$(dirname "$0")/.."
: "${ANDROID_HOME:?set ANDROID_HOME to your Android SDK}"
: "${ANDROID_NDK_HOME:?set ANDROID_NDK_HOME to your Android NDK}"

tools="$ANDROID_HOME/build-tools/35.0.0"
platform="$ANDROID_HOME/platforms/android-34/android.jar"
case "$(uname -s)-$(uname -m)" in
  Linux-*) ndk_host=linux-x86_64 ;;
  Darwin-*) ndk_host=darwin-x86_64 ;;
  *) echo "unsupported host: $(uname -s)-$(uname -m)" >&2; exit 1 ;;
esac
export BLOOD_CC="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/$ndk_host/bin/aarch64-linux-android28-clang"
[ -x "$BLOOD_CC" ] || { echo "missing NDK compiler: $BLOOD_CC" >&2; exit 1; }

rm -rf build/apk
mkdir -p build/apk/lib/arm64-v8a build/apk/classes build/apk/dex

echo "==> building libbloodnotes.so with Blood"
blood build bnapp.main --release --emit cdylib --target android-arm64 \
  -o build/apk/lib/arm64-v8a/libbloodnotes.so

pdfium_sha="bc8b038ae4612309521b25e99bea854f568fda7e77ce464819ae24830c547a75"
pdfium_lib="${BLOOD_PKG_CACHE:-$HOME/.cache/blood/v1/pkgs}/native/$pdfium_sha/lib/libpdfium.so"
if [ ! -f "$pdfium_lib" ]; then
  echo "missing PDFium arm64 library at $pdfium_lib (blood build should have fetched the Ffi archive)" >&2
  exit 1
fi
cp "$pdfium_lib" build/apk/lib/arm64-v8a/libpdfium.so
ls -la build/apk/lib/arm64-v8a

echo "==> compiling Java host shims (dex)"
mapfile -t java_sources < <(find app/android/java -name '*.java' | sort)
javac -source 8 -target 8 -Xlint:-options -bootclasspath "$platform" \
  -d build/apk/classes "${java_sources[@]}"
mapfile -t class_files < <(find build/apk/classes -name '*.class' | sort)
"$tools/d8" --release --min-api 28 --lib "$platform" --output build/apk/dex "${class_files[@]}"
ls -la build/apk/dex/classes.dex

echo "==> packaging APK"
"$tools/aapt2" compile --dir app/res -o build/apk/res.zip
"$tools/aapt2" link --manifest app/AndroidManifest.xml -I "$platform" \
  -o build/apk/unaligned.apk build/apk/res.zip
cp build/apk/dex/classes.dex build/apk/classes.dex
(cd build/apk && zip -q -0 unaligned.apk lib/arm64-v8a/libbloodnotes.so lib/arm64-v8a/libpdfium.so && zip -q unaligned.apk classes.dex)
"$tools/zipalign" -P 16 -f 4 build/apk/unaligned.apk build/apk/aligned.apk

if [ -n "${SIGNING_KEYSTORE:-}" ]; then
  : "${SIGNING_PASSWORD:?set SIGNING_PASSWORD when SIGNING_KEYSTORE is set}"
  keystore="$SIGNING_KEYSTORE"
  alias=release
else
  keystore=build/apk/debug.keystore
  alias=debug
  export SIGNING_PASSWORD=android
  keytool -genkeypair -keystore "$keystore" -alias "$alias" -keyalg RSA -keysize 2048 \
    -validity 10000 -storepass:env SIGNING_PASSWORD -keypass:env SIGNING_PASSWORD \
    -dname "CN=Bloodnotes Debug" >/dev/null 2>&1
fi
"$tools/apksigner" sign --ks "$keystore" --ks-key-alias "$alias" \
  --ks-pass env:SIGNING_PASSWORD --key-pass env:SIGNING_PASSWORD \
  --out build/bloodnotes.apk build/apk/aligned.apk
"$tools/apksigner" verify build/bloodnotes.apk
echo "Built $(pwd)/build/bloodnotes.apk"

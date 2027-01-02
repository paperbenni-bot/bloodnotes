#!/usr/bin/env bash
# Builds the VitePress site into dist/site/ plus version.json for GitHub Pages.
set -euo pipefail
cd "$(dirname "$0")/.."

manifest=app/AndroidManifest.xml
version=$(sed -n 's/.*android:versionName="\([^"]*\)".*/\1/p' "$manifest" | head -1)
code=$(sed -n 's/.*android:versionCode="\([^"]*\)".*/\1/p' "$manifest" | head -1)
[ -n "$version" ] && [ -n "$code" ] || { echo "could not read version from $manifest" >&2; exit 1; }

if [ ! -x site/node_modules/.bin/vitepress ]; then
  echo "site dependencies are missing; run: npm ci --prefix site" >&2
  exit 1
fi

repo="https://github.com/paperbenni-bot/bloodnotes"
export SITE_BASE="${SITE_BASE:-/bloodnotes/}"
npm --prefix site run build

rm -rf dist/site
mkdir -p dist/site
cp -R site/.vitepress/dist/. dist/site/
# Screenshots are served from https://github.com/paperbenni-bot/assets (bloodnotes/), not copied
# from this repo.

# Bake the version into every page (download links, labels) so the built site never contains
# a placeholder and always links to the versioned release files. The token avoids Markdown
# emphasis syntax (`__...__` would render as bold) and URL percent-encoding.
find dist/site -name '*.html' -print0 | xargs -0 sed -i "s/BNVERSIONTOKEN/$version/g"
if grep -rqE 'BNVERSIONTOKEN|%25VERSION%25|__VERSION__|<strong>VERSION</strong>' dist/site --include='*.html'; then
  echo "error: unreplaced VERSION placeholder in built site" >&2
  exit 1
fi

cat > dist/site/version.json <<JSON
{
  "version": "$version",
  "versionCode": $code,
  "tag": "v$version",
  "release_url": "$repo/releases/tag/v$version",
  "releases_url": "$repo/releases",
  "assets": {
    "android_apk": "$repo/releases/latest/download/bloodnotes-$version.apk",
    "android_apk_legacy": "$repo/releases/latest/download/bloodnotes.apk",
    "linux_x86_64": "$repo/releases/latest/download/bloodnotes-$version-linux-x86_64.tar.gz",
    "linux_binary": "$repo/releases/latest/download/bloodnotes-$version-linux-x86_64",
    "linux_appimage": "$repo/releases/latest/download/bloodnotes-$version-linux-x86_64.AppImage"
  }
}
JSON
chmod 644 dist/site/version.json
ls -la dist/site

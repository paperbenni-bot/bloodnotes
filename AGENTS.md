# Bloodnotes agent guide

Bloodnotes is a Notewise/GoodNotes-style stylus notebook for **Android and Linux** written in
[Blood](https://github.com/anomalyco/blood) `0.0.30`. This file is the map for agents and new
contributors; user-facing documentation lives in `README.md` and `site/`.

## Non-negotiable constraints

- **App logic stays pure Blood.** Model, archives, layout, ink, gesture/fling physics, UI and
  tests live in `core/`. Do not move product logic into Java/C or shell scripts.
- **Platform glue stays narrow and documented.**
  - Android C23 host under `app/android/host/` is vendored from Blood `pkg/ui` with local
    patches. Read `app/android/HOST_PATCH.md` before touching or re-vendoring it.
  - Java shims under `app/android/java/` are limited to platform work Blood cannot do yet
    (updater/PackageInstaller, SAF storage picker). Everything else is Blood.
  - `app/main.blood` (NativeActivity export shell) and `linux/main.blood` (desktop entry,
    updater worker, headless CLI) own platform I/O and event loops only. Shared stateful
    algorithms belong in `hostkit/` or `core/`.
- **Do not keep the render loop busy permanently.** Frames are scheduled only while work is
  active (`input.fling_active`, `ink.tile_pending`, gestures/motion). Android returns
  `REQ_WANTS_FRAME` only for active work and steps from `EV_TICK`; Linux uses self-perpetuating
  `Cmds.after` `FlingTick` / `TileTick` timers. State mutated outside `route_with` must
  invalidate the scene before `frame_with` or Android skips drawing (see v0.6.1).
- **No Android emulator testing.** The user tests on a real tablet. Verify Android changes by
  compiling the APK, reasoning from the host/Java code, and keeping pure-Blood tests; do not
  claim emulator validation.
- **Pure-Blood kinetic fling** is shared by both platforms (no Android `VelocityTracker` /
  `OverScroller`). Do not add platform physics glue.
- **Screenshots are external.** They live in public repo `paperbenni-bot/assets` under
  `bloodnotes/` and are linked from README/site via raw URLs. Render to a temp folder and copy
  into an assets checkout only when intentionally refreshing visuals for a major visual release.
- **Legacy formats are gone.** `.bnote` is the v2 ZIP archive (no v1 JSON support). Touch only
  the current format unless deliberately changing it.

## Repository map

```
core/                 bncore — pure Blood model, state, ink, UI, agent, tests (no platform I/O)
  model.blood         Page/Stroke/Notebook/Doc, palettes, templates, library helpers
  archive.blood       .bnote v2 ZIP, lazy page inflate helpers, PDF import archive helper
  state.blood         domain state structs (View/Input/History/Pdf/Ink/Host/Update) + helpers
  layout.blood        page geometry, fit/zoom/pan clamp, continuous layout scroll
  updater.blood       version tag parsing/comparison
  edit/
    update.blood      Msg dispatcher: tools, ink capture/erase, undo/redo, pages, layout
    fling.blood       kinetic fling: pan samples, velocity estimate, exponential decay, timers
    gesture.blood     two-finger pan/zoom end/settle helpers
  ink/
    ink.blood         ribbon tessellation (Catmull-Rom, caps, AA fringe), GPU tri conversion
    raster.blood      CPU triangle rasterizer + sRGB RGBA8 tile encoder
    index.blood       per-page spatial stroke index + conservative stroke bbox
    cache.blood       page-anchored 256 px dry-ink tile cache (incremental append, LRU, budget)
    previews.blood    low-res full-page ink previews for continuous layouts
  ui/
    draw.blood        top-level screen dispatcher
    editor.blood      editor stage, tiles/PDF/previews, live wet ink, pointer mapping
    home.blood        library, empty state, folder gate, "+" menu
    templates.blood   template line/dot geometry + template picker
    widgets.blood     buttons, pills, banners, positioned page boxes
    theme.blood       compile-time colour palette constants + helpers
    icons.blood       icon indices/lookup + upload; icon_masks.blood is generated
  agent.blood         text command language (`--exec` / `--exec-live`)
  demo.blood          seeded sample notebooks and named demo states
  core_tests.blood    35 pure-Blood host tests (`blood test`)
pdfkit/               bnpdf — PDFium 8244 FFI: render viewport, export vector ink over PDF
hostkit/              bnhost — shared stateful PDF viewport/thumbnail/export prep (no I/O)
app/                  bn_android — NativeActivity cdylib + vendored C23 host + Java shims
linux/                bn_linux — desktop window, updater worker, headless CLI/smoke tools
tools/icons/          build-time Lucide SVG -> core/ui/icon_masks.blood generator
site/                 VitePress website (downloads/status/screenshots)
scripts/              build-linux.sh, build-apk.sh, build-site.sh, linux-clang
.github/workflows/    CI: test -> APK + Linux + site -> continuous/tag release -> Pages
```

Dependency direction: `core` → (`ui`, `ui.tokens`, `motion`, `image`, `zip`, ...);
`pdfkit` → `core` (uses `bn.Page`/`bn.Stroke`/`bn.stroke_width` directly, owns PDFium FFI);
`hostkit` → `core`, `pdfkit`, `ui`; `app`/`linux` → `core`, `pdfkit`, `hostkit`, `ui`.
Keep `core` free of platform I/O and PDFium.

## State model

`State` is grouped by domain so call sites read as sentences:

- `s.doc` (and navigation: `screen`, `open_id`, `page_ix`, active tool fields, `content_rev`)
- `s.view` — camera/zoom/pan/layout/viewport size/display scale/safe areas/reduce motion
- `s.input` — pointer pressure/tool kind, active gesture + current stroke, pan samples,
  kinetic fling, two-finger pan/zoom flags, host tick flags
- `s.history` — per-page undo/redo stacks
- `s.pdf` — uploaded viewport/low-res textures + camera signature, cached PDFium handles,
  bytes, page handle, continuous PDF thumbnails
- `s.ink` — ink revision + incremental append metadata, dry-ink `cache` + visible tile grid,
  page previews
- `s.host` — persistence/folder/one-shot request flags, notice, icon textures, window host,
  Linux paths
- `s.update` — updater banner stage/tag, installer/restart requests

Add fields to the matching domain rather than growing `State` itself. Changes that mutate
state outside `bn.on` (host tick loops) must bump/invalidate as needed so the UI redraws.

## Adding or changing features

- **New tool / gesture / editing action:** add a `Msg` variant in `core/state.blood`, handle it
  in `core/edit/update.blood` (or `gesture.blood`/`fling.blood`), emit it from the editor input
  mapping in `core/ui/editor.blood`, and add a focused test in `core/core_tests.blood`.
  Tool icons: edit `core/ui/icons.blood` and `tools/icons/main.blood`, then regenerate masks.
- **New screen or widget:** add it under `core/ui/` in namespace `bn`, wire it from
  `core/ui/draw.blood`; use palette constants from `core/ui/theme.blood` rather than raw hex
  literals. Sibling files in the same package/namespace can call private free functions.
- **Ink rendering/caching:** `core/ink/`. The tessellator feeds both GPU triangles and the CPU
  tile rasterizer — keep them identical. Dry tiles are 256 px (128 px preview while panning);
  the spatial index persists across zoom; blank tiles skip raster/upload; cache cap is
  `visible_grid + TILE_EXTRA` with tick-protected eviction. Never add per-frame work proportional
  to total stroke count on warm frames.
- **PDF behavior shared by both platforms:** put stateful logic in `hostkit/host.blood`
  (viewport render, low-res sheet, thumbnails, export). Hosts pass bytes in and keep only
  storage reads/writes. `bnpdf` exports accept `bn.Page`/`bn.Stroke` directly — no duplicate
  export structs.
- **Platform capabilities:** Android-only host events live in `app/main.blood` + patched
  `app/android/host/native_activity.c`; document changes in `HOST_PATCH.md`. Linux-only CLI/updater
  work lives in `linux/main.blood` / `linux/updater.blood`. Keep behavior parity where it belongs
  in core/hostkit.

## Build, test, lint, format

Toolchain pin is in `workspace.blood` (`toolchain: "0.0.30"`). Run from repo root:

```sh
blood check
blood lint                 # reads blood-lint.json (lexicon: true); keep it at 0 findings
blood lint --dead          # keep at 0 dead definitions (exits 1 if any)
blood test                 # 35 pure-Blood tests
blood pkg fetch            # first run after a clean checkout

# Linux build (needs clang-19; stages build/libpdfium.so; patchelf optional)
./scripts/build-linux.sh
LD_LIBRARY_PATH=$PWD/build VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ./build/bloodnotes-linux --demo editor --headless-render /tmp/editor.png --frames 2

# Android signed APK (arm64-v8a; NDK r27+, SDK 34, build-tools 35, JDK 17)
ANDROID_HOME=... ANDROID_NDK_HOME=... \
SIGNING_KEYSTORE=... SIGNING_PASSWORD=... ./scripts/build-apk.sh   # -> build/bloodnotes.apk

# Website + version.json (version comes from app/AndroidManifest.xml)
npm ci --prefix site
./scripts/build-site.sh
```

Useful smoke/benchmark commands (Linux headless, lavapipe):

```sh
./build/bloodnotes-linux --demo flood --headless-render /tmp/flood.png --frames 2
./build/bloodnotes-linux --demo flood --size 800x1280 --exec "zoom 4" --headless-render /tmp/z.png --frames 2
./build/bloodnotes-linux --folder /tmp/notes --exec "new ruled; title T; stroke 0.2,0.3,0.6 0.5,0.4,0.8" --save --dump
./build/bloodnotes-linux --folder /tmp/pdfnotes --import-pdf examples/lecture.pdf \
  --exec "open 0; tool pen; stroke 0.1,0.1,0.5 0.2,0.15,0.8" --save --export-pdf \
  --headless-render /tmp/pdf.png --frames 2
```

Remember: `--exec` runs before opening a window; `--headless-render` is required to avoid a
display. `--exec-live` runs commands one by one and refreshes caches between them.
`--size WxH` sets the logical viewport; `--no-tiles` forces the vector fallback; `--preview-zoom`,
`--preview-pan` and `gesture-pan`/`gesture-end` simulate live gestures.

## Upgrading Blood

Follow the toolchain's `UPGRADE.md` (`blood update`, then inspect `share/migrations/`):

1. `blood update` / `blood toolchain list`; update `workspace.blood` pin.
2. `BLOOD_TOOLCHAIN=local blood pkg update` (commit `package.lock`).
3. `BLOOD_TOOLCHAIN=local blood rewrite --to NEW --from OLD --apply` and handle notes.
4. Re-vendor changed `pkg/ui` headers/host files for Android:
   - copy matching `ui_host_abi.h`, `ui_host_abi_gen.h`, `ui_clips.h`, `mac/ui_types.h`,
     `ui_icons.h`, `AndroidApp.h` from the Blood tag;
   - re-apply local patches from `app/android/HOST_PATCH.md` to `native_activity.c` and
     `image_store.h`; update the tag in `HOST_PATCH.md`;
   - update the Blood version in `.github/workflows/android.yml`, README and scripts.
5. Update `.github/workflows/android.yml` pinned Blood download/version, then run
   `blood check && blood lint && blood lint --dead && blood test`, build Linux + APK, and
   smoke-render.

Current lint config (`blood-lint.json`) enables `lexicon`. Keep the tree clean: no dead code,
no `large_copy_struct`, no `needless_clone`, no forwarding wrappers (use defaulted parameters),
no multiple boolean parameters on new helpers. `InkTri` is intentionally move-only.

## Releasing

1. Bump the version everywhere: `core/state.blood` (`APP_VERSION`),
   `app/AndroidManifest.xml` (`versionCode` + `versionName`), all package manifests
   (`core`, `pdfkit`, `hostkit`, `app`, `linux`), README download links/status and
   `site/index.md` status. `scripts/build-site.sh` reads the manifest version and bakes
   `version.json` + `__VERSION__` links.
2. Run checks/tests + Linux/APK builds and smoke tests (the CI workflow runs the full smoke
   list; mirror the important ones locally).
3. Commit to `main`, push, tag `vX.Y.Z`, push the tag; CI publishes the versioned release and
   legacy aliases, updates `/releases/latest`, the `continuous` prerelease, and GitHub Pages.
4. Verify release assets and `https://paperbenni-bot.github.io/bloodnotes/version.json`.
5. Screenshots: only refresh external `paperbenni-bot/assets/bloodnotes/*.png` for major visual
   releases (push there separately; raw URLs are linked by README/site).

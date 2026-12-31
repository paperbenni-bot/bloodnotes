# Bloodnotes

### [**Website & downloads → paperbenni-bot.github.io/bloodnotes**](https://paperbenni-bot.github.io/bloodnotes/)

Handwritten notes that live in **plain files you own**, for Android and Linux, written in
[Blood](https://github.com/anomalyco/blood) (0.0.28).

Every notebook is one `<slug>-<id>.bnote` ZIP archive inside a folder you pick; every imported
PDF is a linked ordinary `.pdf` beside it or embedded inside the archive. On Android the folder
is chosen with the system document picker (storage access framework); on Linux it is a normal
directory (default `~/Bloodnotes`). Point both at a Syncthing folder and your notes sync between
tablet and desktop without an account or a cloud. Ink is stored as vector strokes, so it stays
sharp at every zoom level; PDF pages are rendered from the original vector PDF (PDFium) and
exported as a copy of the original PDF with ink added as real vector path objects.

## Download

| | |
|---|---|
| **Website (start here)** | **https://paperbenni-bot.github.io/bloodnotes/** |
| **Android APK (v0.4.1, arm64-v8a, Android 9+)** | [bloodnotes-0.4.1.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.4.1.apk) |
| **Linux bundle (v0.4.1, x86_64)** | [bloodnotes-0.4.1-linux-x86_64.tar.gz](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.4.1-linux-x86_64.tar.gz) |
| **All releases** | https://github.com/paperbenni-bot/bloodnotes/releases |
| **Continuous build of `main`** | https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous |

APK and Linux files carry the version in their names, so successive downloads no longer
overwrite or collide in your Downloads folder. The unversioned `bloodnotes.apk` /
`bloodnotes-linux-x86_64` names remain published as legacy aliases only so phones running
v0.2.1 can still find the next update.

Linux bundle: `tar -xzf bloodnotes-0.4.1-linux-x86_64.tar.gz && ./bloodnotes-linux-x86_64`
(the archive contains the binary and `libpdfium.so`; the in-app updater replaces just the
binary, so keep the folder together).

> **Status: v0.4.1 — high-zoom tile cache fix, full-page PDF gesture sheet, faster wet drawing.**
> - **Fixed high-zoom flicker, missing rectangles and misplaced stroke fragments:** at 400% on
>   high-resolution tablets the screen can show more than 64 tiles (e.g. 8×11 = 88 tiles on a
>   1600×2560 physical viewport). The LRU cap evicted tiles still referenced by the current grid,
>   freed their image slots and let later uploads reuse those ids — producing missing cells,
>   stroke pieces from another tile and constant rebuild thrash. The cache cap is now
>   `visible_grid + 8` and eviction never touches a tile claimed for the current tick; draw
>   calls during an active wet stroke return before any grid bookkeeping.
> - **Long pans inside one gesture no longer reveal blank PDF margins:** every PDF page also
>   gets a cached full-page low-resolution texture (max side 1024 px). During a pan/zoom gesture
>   it sits under the transformed viewport texture, so margins exposed by a long pan or
>   zoom-out show the complete page immediately (crisp viewport region on top, low-res sheet
>   underneath); settling still re-renders the viewport at full resolution. Pure pan gestures
>   also refresh the ink tile grid incrementally, so ink does not leave blank cells while
>   panning.
> - Added `--size WxH` (agent/benchmark surfaces, e.g. `--size 800x1280 --exec "open 0; zoom 4"`)
>   and CI smoke checks for the 88-tile zoom case, the 10k-stroke flood page and the
>   pan-gesture sheet.
>
> **v0.4.0 — Notewise-class ink engine: variable-width ribbon meshes + tiled dry-ink cache.**
> - **Brush geometry** — every stroke is now one filled, variable-width ribbon polygon:
>   centripetal Catmull-Rom centreline with clamped neighbour knots, adaptive flatness
>   tessellation, pressure-driven radius, round caps, and a two-rail anti-aliasing fringe.
>   The same tessellator feeds live GPU triangles and the CPU dry-ink rasterizer.
> - **Wet/dry split** — committed ink lives in page-anchored 256 px tiles (physical-pixel exact,
>   one tile = 256 display pixels; transparent overlay above paper/PDF). While writing, only the
>   active stroke, its memoized finalized head, and a fading temporary predicted tail are
>   tessellated. Long wet strokes re-tessellate at most the last few samples per frame.
> - **Scales to huge pages** — tile rasterization is incremental: a finished pen stroke is
>   composited only into the tiles it touches; highlighters re-bake only touched tiles (so they
>   stay under existing pen ink); undo/erase mark tiles stale and rebuild lazily. Frames draw a
>   handful of tile images, so cost is independent of vector count.
> - **Input** — Android now consumes every coalesced historical stylus sample with its pressure
>   in time order; capture radius adapts to zoom; pressure uses a distance-adaptive filter;
>   zoomed-in writing keeps sub-pixel detail.
> - **Measured here (Linux headless, lavapipe Vulkan, 411×860@2x, cold process):** a 2,500-stroke
>   / 30,000-point page renders in **0.46 s**; a 10,000-stroke / 120,000-point scribble-flood
>   page renders in **0.66 s** (base start-up 0.29 s). The same 10,000-stroke page through the
>   old vector-every-frame path takes 3.04 s and a 125 ms GPU submit — tiles are 4.6× faster cold
>   and make per-frame cost constant. Full details and honest limits are in
>   [How ink scales](#how-ink-scales).
> - Keeps v0.3.0's zoom to 3200%, gesture-time cached PDF/tile transforms, aspect-correct PDF
>   pages, the single “+” menu with linked/embedded PDFs, `.bnote` v2 lazy-page archives (no
>   legacy format support), and versioned releases with in-app updates.
> - Covered by 26 pure-Blood host tests plus CI APK/Linux builds and PDF/archive smoke checks.
>   Still to come: PDF text search, share sheet, lasso, text boxes, notebook rename/delete,
>   partial eraser, true multiply highlighter blend (see Roadmap).
>
> **Upgrading from v0.2.1 or earlier:** those builds were signed with a different throwaway CI
> key, so Android will refuse to install over them. Uninstall once. Every release from v0.2.2
> on uses the same release signing key, so in-app updates work from v0.2.2 onward.

## Screenshots

<p align="center">
  <img src="screenshots/home.png" width="30%" alt="Library screen with three sample notebooks, version link and update check">
  &nbsp;
  <img src="screenshots/editor.png" width="30%" alt="Editor: ruled page with variable-width ribbon ink and highlighter, color and size options, toolbar">
  &nbsp;
  <img src="screenshots/zoom.png" width="30%" alt="Zoomed page with vector ink staying sharp">
</p>
<p align="center">
  <img src="screenshots/pdf.png" width="30%" alt="Annotated PDF: highlighter and pen ink over a lecture PDF, exported banner">
  &nbsp;
  <img src="screenshots/plus.png" width="30%" alt="Plus menu: Handwritten note, Import PDF, Link file / Embed in note">
  &nbsp;
  <img src="screenshots/stress.png" width="30%" alt="Stress demo: 2,500 strokes rendered through the tiled ink cache">
</p>
<p align="center">
  <img src="screenshots/live.png" width="30%" alt="Live wet stroke with split head/tail and fading predicted tail">
  &nbsp;
  <img src="screenshots/templates.png" width="23%" alt="Template picker: Blank, Ruled, Grid, Dots">
  &nbsp;
  <img src="screenshots/folder.png" width="23%" alt="First-run folder chooser explaining plain .bnote files and Syncthing">
  &nbsp;
  <img src="screenshots/highlight.png" width="23%" alt="Highlighter selected with its own palette and sizes">
</p>

These are offscreen renders from the Linux build of the same `bn.draw`/`bn.on` UI that ships in
the APK (`--demo <state> --headless-render out.png --frames 2`).

## What works in v0.4.1

- **Library and notebooks.** Grid of notebook covers, page and notebook counts, empty library
  state, template picker with Blank / Ruled / Grid / Dots, add pages, page navigation.
- **Vector ink.** Pen and highlighter strokes store sampled points with pressure; eraser removes
  whole strokes; 40-step undo/redo per page; zoom (50–3200%), pan (finger/mouse drag), fit reset.
  Strokes are filled variable-width ribbons with Catmull-Rom centrelines and adaptive
  tessellation. Committed ink is rasterized into tiles; the live stroke is drawn as GPU triangles.
- **Stylus support.** On Android the patched host forwards `MotionEvent` pressure/tool type,
  consumes every coalesced historical sample in time order, pressure changes pen width, the
  stylus eraser button erases, finger drags pan instead of drawing, and a stylus landing while a
  finger/palm is down cancels the finger stroke. Palm touches reported as `TOOL_TYPE_PALM` are
  ignored. Desktop uses a constant 0.55 pressure.
- **Plain-file storage v2 and Syncthing.** One `.bnote` ZIP archive per notebook in the chosen
  folder: `notebook.json` metadata, one DEFLATE-compressed `pages/NNNNN.ink` per page, optional
  `embedded.pdf`. Opening the library inflates metadata only; opening a page inflates that page
  only; saving keeps untouched compressed entries byte-for-byte and rewrites metadata + loaded
  pages. Android writes through the persisted SAF tree permission; Linux writes atomically.
  Opening the library reloads the folder, so edits synced from another device appear.
- **PDF notebooks.** Every `.pdf` in the notes folder that no notebook references yet becomes a
  PDF-backed notebook (one ink page per PDF page) whose logical page size matches the PDF's
  first page (landscape/Letter PDFs are not squished). **Import PDF** from the “+” menu copies
  a PDF into the folder (Android system picker, Linux `zenity` picker or `--import-pdf FILE`).
  Choose **Link file** (ordinary sibling `.pdf`) or **Embed in note** (stored uncompressed as
  `embedded.pdf` inside the `.bnote` ZIP; the note keeps working without the sibling).
  Pages are rendered by PDFium from the vector source for the current viewport at exactly the
  physical display density; ink tiles and the wet stroke sit above. During pan/zoom gestures the
  cached viewport texture and cached ink tiles are transformed by the UI with no PDFium calls;
  a cached full-page low-res sheet fills any PDF margin exposed by a long pan/zoom, pure pans
  refresh exposed ink tiles incrementally, and when the gesture settles both refresh at full
  resolution. Cached PDFium document/page handles are reused. **Export** (share icon) writes `<name>-annotated.pdf` beside the notebook: original
  PDF plus every stroke as real PDF path objects (pressure widths for pen, translucent Multiply
  highlighter), so text stays selectable and links survive. Exported `*-annotated.pdf` files are
  not auto-imported as notebooks.
- **Updater.** Same flow as the Set game: GitHub latest release → background download → banner
  with Install; Android uses PackageInstaller, Linux replaces the binary and restarts.
- **Cross-platform + agent control.** Identical UI on Android and Linux. The Linux binary can
  run headless scripts and render PNGs without a display (lavapipe/Vulkan), so agents can drive
  state and inspect screenshots.

## How ink scales

The design follows the common architecture of low-latency note/drawing engines (Notewise does
not publish internals; its changelogs/public write-ups from Noto, MathNotes/mobile-ink, Wacom
WILL and Android stylus guidance point at the same set of techniques):

1. **Capture every sample.** Android batches stylus samples in `MotionEvent` history; the patched
   host emits each historical sample in time order with its own pressure before the current one.
   Capture uses a zoom-adaptive screen-space minimum distance and a distance-adaptive pressure
   filter, so zoomed-in strokes keep detail while slow-pen pressure noise is suppressed.
2. **Model a stroke as a filled ribbon.** `core/ink.blood` fits a centripetal Catmull-Rom
   centreline (neighbour knots clamped to 0.3–4× the segment to avoid f32 cancellation and
   low-tension cusps), adaptively subdivides each segment by midpoint flatness and chord length,
   offsets by a pressure-driven variable radius, adds round caps, and surrounds the opaque core
   with an alpha fringe for analytic-quality anti-aliasing. Each stroke is a non-overlapping
   strip, so translucent highlighters do not double-blend at joins.
3. **Wet ink is separate.** The active stroke is drawn as GPU triangles. Long wet strokes are
   split at an 8-sample checkpoint: the finalized head is memoized and shared with the tail via
   an identical boundary normal/cross-section; only the short tail (plus a temporary fading
   kinematic prediction) is re-tessellated per frame. Predicted samples are render-only and never
   stored.
4. **Dry ink is tiled.** `core/inkcache.blood` rasterizes committed strokes with the same
   tessellator (premultiplied linear blend, CPU) into 256×256 transparent page-anchored tiles.
   At rest `tilescale = view_scale × display_density`, so each tile is exactly 256 display pixels
   on screen and the GPU blits it 1:1 (no seams, no blur). Only visible tiles are baked.
   Paper/template/PDF stay below; tiles contain only ink. A tile buffer is kept in RAM so the
   next edit is incremental:
   - appended pen stroke: composited only into tiles its bbox touches; all other tiles keep
     their pixels (metadata updated in O(tiles));
   - appended highlighter: only tiles it touches are re-baked from scratch, preserving
     highlighters-under-pen order everywhere else;
   - undo/redo/erase: visible tiles are marked stale and re-baked lazily when visible;
   - page or zoom change: old tiles are released and the visible grid is rebuilt.
   Tiles are LRU-bounded (64), uploaded through `WindowHost.image`, and released when leaving
   the editor.
5. **Frames cost O(visible tiles), not O(vectors).** The editor draws a grid of tile images inside
   a page-clipped box (positioning uses non-negative padding plus Start/End alignment, so zoomed/
   panned pages can sit at negative offsets). While a pan/zoom gesture is active the host skips
   tile rebuilding: the existing grid moves/scales with the camera for free, matching the cached
   PDF texture trick, and refreshes on settle.
6. **Lazy pages and PDFs.** `.bnote` v2 pages are independently compressed and inflated on
   demand; PDFium document/page handles are cached; PDF pages render only the viewport and only
   when the camera signature changes. Opening a page builds tiles only for what is on screen.

**Measured on this Linux headless machine (lavapipe software Vulkan, 411×860@2x, cold process
including start-up):**

| State | Strokes / points | Time | GPU submit |
|---|---|---|---|
| `--demo home` (baseline start-up) | 0 | 0.29 s | ~4 ms |
| `--demo stress` (tiled) | 2,500 / 30,000 | 0.46 s | ~4.5 ms |
| `--demo flood` (tiled) | 10,000 / 120,000 | 0.66 s | ~4.4 ms |
| `--demo flood --no-tiles` (old-style full vector mesh) | 10,000 / 120,000 | 3.04 s | 125 ms |

**Honest limits:** the ribbon tessellation runs on the CPU (one GPU triangle batch, not a
geometry shader); highlighters use translucent source-over blending rather than true multiply
blending because `pkg/ui` exposes no multiply blend mode (the exported PDF does use Multiply);
during a pinch-zoom gesture the old ink tiles scale (slightly soft) and zooming far out can show
un-cached ink margins until settle, while PDFs always show the full-page low-res sheet underneath
(pure pan gestures refresh ink tiles incrementally); the tile cache is per open page (revisiting
a dense page re-bakes visible tiles) and holds float RGBA buffers for the visible grid + 8 tiles;
Android motion prediction is our own kinematic extrapolation rather than the AndroidX/system
predictor; and the eraser is whole-stroke (stale tiles rebuild on release, not per-finger-move).

## Notes folder and Syncthing

- Android: first launch shows **Choose a notes folder**. Pick a folder in shared storage (for
  example one Syncthing manages). The app keeps read/write permission across restarts.
  `Change` in the library footer opens the picker again; returning home reloads the folder.
  Dropping a `.pdf` into the folder creates a PDF notebook on the next library reload.
- Linux: `~/Bloodnotes` by default, or `--folder DIR`.
- File names are readable slugs plus the notebook id (`lecture-notes-1.bnote`). A `.bnote` file
  copied twice is repaired on load (the duplicate gets a fresh id).
- Sync semantics are last-writer-wins per file, as with any file sync. Don't edit the same
  notebook on two devices at the same moment; Syncthing conflict copies are kept as separate
  files.

## Agent control (Linux)

```sh
# render a named demo state (home, editor, highlight, eraser, zoom, page2, grid, dots,
# templates, empty, folder, plus, stress, flood, live)
./bloodnotes-linux --demo editor --headless-render editor.png --frames 2

# drive state without a window and print the document JSON
./bloodnotes-linux --folder /tmp/notes \
  --exec "new ruled; title Field notes; tool pen; color 1; size 1;
          stroke 0.2,0.3,0.6 0.35,0.4,0.8 0.5,0.35,0.5; undo; redo" \
  --save --dump

# import a PDF, write on it, export the annotated copy and render a screenshot
./bloodnotes-linux --folder /tmp/notes --import-pdf examples/lecture.pdf \
  --exec "open 0; tool highlighter; color 0; stroke 0.07,0.26,0.5 0.3,0.26,0.5;
          tool pen; color 1; stroke 0.1,0.35,0.5 0.4,0.35,0.7" \
  --save --export-pdf --headless-render pdf.png --frames 2

# exercise incremental tile updates: each command is applied as its own event
./bloodnotes-linux --folder /tmp/notes --exec "open 0" \
  --exec-live "tool pen; stroke 0.1,0.2,0.5 0.3,0.3,0.8; tool highlighter; stroke 0.1,0.19,0.5 0.5,0.19,0.5" \
  --headless-render after.png --frames 2

# visual gesture checks: cached PDF/tile texture transformed without re-rendering
./bloodnotes-linux --folder /tmp/pdfnotes --exec "open 0" --preview-zoom 1.8 \
  --headless-render zoom-gesture.png --frames 2
```

Commands (`;` or newline separated): `demo <name>`, `home`, `templates`, `new <blank|ruled|grid|dots>`,
`open <index>`, `title <text>`, `page <n>`, `prev-page`, `next-page`, `add-page`,
`tool <pen|highlighter|eraser>`, `color <i>`, `size <0|1|2>`, `zoom <f>`, `pan <x> <y>`,
`undo`, `redo`, `stroke x,y,p x,y,p ...` (normalized page coordinates + pressure), `erase <x,y>`.
`--save` writes the changed notebook to the folder; `--export-pdf` writes the annotated PDF;
`--dump` prints the in-memory document JSON without opening a window. `--import-pdf FILE` copies
a PDF into the folder and creates its notebook on load; `--embed-pdf` embeds it in the archive.
`--preview-zoom R` / `--preview-pan DX,DY` leave a gesture active for the final render;
`--exec-live "cmds"` runs commands one-by-one after opening the window and refreshes the tile
cache between them; `--no-tiles` forces the vector fallback renderer; `--size WxH` sets the
logical viewport (e.g. `--size 800x1280` at 2× = 1600×2560 physical, which shows 88 tiles at
400% zoom).

## Roadmap

- **Next** — PDF text search (PDFium text API) with jump-to-page; share sheet on Android;
  lasso selection; text boxes; notebook rename/delete; partial-stroke eraser; PDF outlines;
  per-page tile cache reuse across page switches; tiled full-page PDF cache so long pans inside
  one gesture never reveal unrendered margins.
- **Later** — true multiply-blended highlighter rendering; images; handwriting OCR; shapes;
  tape; audio; optional infinite canvas; hand-drawn scribble-to-fill shapes.

## How it is built

```
core/                 bncore — pure Blood model, ink engine, tile cache, UI, demos, agent
  model.blood         Page/Stroke/Notebook/Doc, templates, JSON helpers, folder/PDF helpers
  archive.blood       v2 .bnote ZIP: metadata, lazy per-page compressed entries, embedded PDF
  ink.blood           Catmull-Rom variable-width ribbon tessellation, caps, AA fringe, live
                      split head/tail, CPU triangle rasterizer, tile RGBA8 encoder
  inkcache.blood      page-anchored 256 px dry-ink tiles, incremental append, LRU, visible grid
  state.blood         State, Msg, versions, runtime flags (PDF camera signature, ink revisions)
  update.blood        on(State, Msg, Cmds): drawing, erasing, undo/redo, pages, zoom/pan
  layout.blood        fit/zoom/pan geometry and pressure→width
  theme.blood         light paper-first colours and ink alphas
  draw.blood          all screens: library, templates, editor, tile grid / vector fallback,
                      memoized live head + live tail, toolbar, PDF background
  demo.blood          seeded sample notes, stress/flood/live states
  agent.blood         text command language over the same state
  icons.blood, icon_masks.blood   Lucide masks baked at build time by tools/icons
  core_tests.blood    26 host tests
pdfkit/               bnpdf — PDFium bindings (FFI): render viewport → RGBA, export vector ink
  pdf.blood           FFI declarations, cached doc/page handles, render_loaded, export_doc
  shim/bn_pdf_shim.c  tiny C shim: in-memory FPDF_SaveAsCopy + Multiply blend helper
  package.blood       pinned PDFium 8244 archives (linux-x64, android-arm64)
app/                  bn_android — NativeActivity cdylib
  main.blood          AndroidApp.h exports, folder/PDF load + save, PDF render/export, tiles, updater
  android/host/       vendored Blood 0.0.28 C23 host + local patches (HOST_PATCH.md)
  android/java/       UpdateBridge/UpdateReceiver (copied from Set) and StorageBridge/
                      BloodnotesActivity (SAF folder/PDF picker, .bnote/.pdf read/write)
linux/                bn_linux — desktop window, folder/PDF load + save, PDF/ink render, agent CLI
site/                 VitePress website
tools/icons/          build-time Lucide → base64 alpha masks (pkg/svg)
examples/             lecture.typ + lecture.pdf sample used in screenshots and CI
scripts/              build-linux.sh, build-apk.sh, build-site.sh, linux-clang
.github/workflows/    CI: test → APK + Linux bundle + site → continuous/tag release → Pages
```

- **Blood side.** The UI is `bn.draw(State, ui.View<Msg>)` and `bn.on(State, Msg, ui.Cmds<Msg>)`
  in pure Blood with no FFI, so tests run on the host. Dry ink is a grid of uploaded tile images
  inside a page-clipped box; wet ink, live-head and fallback mesh are `View.tris` GPU triangles
  emitted from one ribbon tessellator. Memos (`ui.View.begin_memo`) cover paper/template, dry
  vector fallback and the live head, so warm frames do no geometry work except the short tail.
- **Android side.** `ui.android.Surface` turns the scene into draw lists; the vendored C23 host
  runs the `ANativeActivity` loop, renders with Vulkan 1.1 and shapes text through Android's
  `Paint`/`Typeface`. Local host patches (see `app/android/HOST_PATCH.md`): safe-area insets,
  updater bridge, stylus pressure/tool event kind 204, coalesced historical stylus samples,
  two-finger pan/zoom events, raw pointer capture, stylus-priority palm handling, and the
  folder-storage JNI bridge.
- **Android Java shims** are limited to platform work Blood cannot do yet: `UpdateBridge` /
  `UpdateReceiver` (GitHub + PackageInstaller, copied from Set), `StorageBridge` (SAF
  `ACTION_OPEN_DOCUMENT_TREE`, `DocumentsContract` file reads/writes, persisted tree URI,
  one-read cache for the two-call size/copy protocol) and a 20-line `BloodnotesActivity`
  subclass that forwards the picker result. Everything else — model, UI, ink engine, tile
  rasterizer, storage format, updater UI, agent — is Blood.
- **PDF side.** `pdfkit` (`bnpdf`) binds PDFium 8244 (BSD/Apache; pinned prebuilt archives
  per target, re-hosted under the `deps-pdfium-8244` prerelease). `render_loaded` maps the
  camera (notebook/page/zoom/pan/viewport/page size) through
  `FPDF_RenderPageBitmapWithMatrix` into a transparent RGBA buffer, composites the page rect
  over white and swaps BGRA→RGBA; hosts upload it as one texture and re-render only when the
  camera signature changes. `export_doc` creates PDF path objects per stroke
  (`FPDFPageObj_CreateNewPath`, width/cap/colour, Multiply for highlighter), inserts them into
  the pages, regenerates content and saves a copy through a small C shim that wraps
  `FPDF_SaveAsCopy` into an in-memory buffer.
- **Linux side.** `ui.Window.open` + wgpu-native Vulkan; updater worker in `pkg/http` +
  `pkg/tls`; headless renders via `--headless-render`. The release bundle ships
  `libpdfium.so` next to the binary (patched rpath `$ORIGIN`).

## Build from source

Needs Blood 0.0.28 on `PATH` and Clang 19.

```sh
blood pkg fetch
blood check
blood test                                   # 26 tests

# Linux build (fetches PDFium for linux-x64; stages build/libpdfium.so; needs patchelf
# or run with LD_LIBRARY_PATH=$PWD/build)
./scripts/build-linux.sh

# Android arm64 APK (needs Android SDK 34, build-tools 35, NDK r27+, JDK; bundles
# libpdfium.so for android-arm64)
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # -> build/bloodnotes.apk

# screenshots (needs Vulkan; lavapipe works headless)
VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json \
  LD_LIBRARY_PATH=build ./build/bloodnotes-linux --demo editor --headless-render editor.png --frames 2
```

Generating icons (only needed when changing the Lucide set):

```sh
blood run gen_icons.main > core/icon_masks.blood
```

## Licence and credits

MIT (see `LICENSE`). Icons are [Lucide](https://lucide.dev) (ISC, `third_party/lucide/LICENSE`),
rasterised at build time. Android text and the C23 host are from Blood (MIT, see
`app/android/BLOOD-LICENSE`). PDF rendering/export uses PDFium 8244 binaries from
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (BSD-3-Clause /
Apache-2.0, LICENSE inside the archive). `pkg/ui`, `pkg/motion`, `pkg/image`, `pkg/svg`,
`pkg/http`, `pkg/tls` come from the Blood repository.

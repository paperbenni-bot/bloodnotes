# Bloodnotes

### [**Website & downloads → paperbenni-bot.github.io/bloodnotes**](https://paperbenni-bot.github.io/bloodnotes/)

Handwritten notes that live in **plain files you own**, for Android and Linux, written in
[Blood](https://github.com/anomalyco/blood) (0.0.28).

Every notebook is one `<slug>-<id>.bnote` JSON file inside a folder you pick, and every
imported PDF is an ordinary `*.pdf` file in the same folder. On Android the folder is chosen
with the system document picker (storage access framework); on Linux it is a normal directory
(default `~/Bloodnotes`). Point both at a Syncthing folder and your notes sync between tablet
and desktop without an account or a cloud. Ink is stored as vector strokes, so it stays sharp at
every zoom level; PDF pages are rendered from the original vector PDF (PDFium) and exported as
a copy of the original PDF with ink added as real vector path objects.

## Download

| | |
|---|---|
| **Website (start here)** | **https://paperbenni-bot.github.io/bloodnotes/** |
| **Android APK (v0.3.0, arm64-v8a, Android 9+)** | [bloodnotes-0.3.0.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.3.0.apk) |
| **Linux bundle (v0.3.0, x86_64)** | [bloodnotes-0.3.0-linux-x86_64.tar.gz](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.3.0-linux-x86_64.tar.gz) |
| **All releases** | https://github.com/paperbenni-bot/bloodnotes/releases |
| **Continuous build of `main`** | https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous |

APK and Linux files now carry the version in their names, so successive downloads no longer
overwrite or collide in your Downloads folder. The unversioned `bloodnotes.apk` /
`bloodnotes-linux-x86_64` names remain published as legacy aliases only so phones running
v0.2.1 can still find the next update.

Linux bundle: `tar -xzf bloodnotes-0.3.0-linux-x86_64.tar.gz && ./bloodnotes-linux-x86_64`
(the archive contains the binary and `libpdfium.so`; the in-app updater replaces just the
binary, so keep the folder together).

> **Status: v0.3.0 — storage v2, plus menu, aspect-correct PDFs, smoother ink.**
> - **Zoom** now goes to 3200% (was 400%).
> - **Pan and zoom gestures** transform the cached PDF viewport texture (zoom + pan via
>   studio-exact affine wrapper) with zero PDFium calls; when the gesture ends the visible
>   region is re-rendered at full physical display resolution. Panning was previously
>   re-rendering at half resolution every move.
> - **PDF aspect ratio** — each notebook stores its own logical page size, taken from the
>   PDF's first page, so Letter, landscape slides and other non-A4 PDFs are no longer
>   stretched into A4. Older PDF notes are corrected from the PDF on load.
> - **One "+" menu** — the FAB opens a Notewise-style popup with *Handwritten note* and
>   *Import PDF* plus a **Link file / Embed in note** choice. The separate import header
>   button is gone. Embedded PDFs live as an uncompressed `embedded.pdf` entry inside the
>   `.bnote` archive and keep working if the sibling file is removed; linked PDFs stay
>   ordinary files in the folder.
> - **Ink engine** — strokes are rendered with midpoint quadratic Bézier smoothing and
>   pressure low-pass filtering instead of raw polylines, and committed page geometry is
>   memoized (`ui.View.begin_memo`) so while writing only the live stroke is rebuilt;
>   committed pages re-encode only on edits or camera changes. A 4,500-segment stress page
>   renders in a 0.28 s cold headless run including startup.
> - **Storage format v2** — `.bnote` is now a ZIP archive: tiny `notebook.json`, one
>   independently DEFLATE-compressed `pages/NNNNN.ink` per page, optional
>   `embedded.pdf`. Opening a notebook reads only metadata; a page inflates on demand;
>   saving rewrites only metadata + loaded pages and preserves untouched compressed entries.
>   Legacy JSON `.bnote` files are **not** backward compatible (per owner request).
> - Covered by 22 pure-Blood host tests plus CI APK/Linux builds and PDF zip smoke checks.
>   Still to come: PDF text search, share sheet, lasso, text boxes, notebook rename/delete,
>   partial eraser, handwriting OCR (see Roadmap).
>
> **Upgrading from v0.2.1 or earlier:** those builds were signed with a different throwaway CI
> key, so Android will refuse to install over them. Uninstall once. Every release from v0.2.2
> on uses the same release signing key, so in-app updates work from v0.2.2 onward.

## Screenshots

<p align="center">
  <img src="screenshots/home.png" width="30%" alt="Library screen with three sample notebooks, version link and update check">
  &nbsp;
  <img src="screenshots/editor.png" width="30%" alt="Editor: ruled page with ink and highlighter, color and size options, pen/highlighter/eraser toolbar">
  &nbsp;
  <img src="screenshots/zoom.png" width="30%" alt="Zoomed page with vector ink staying sharp">
</p>
<p align="center">
  <img src="screenshots/pdf.png" width="30%" alt="Annotated PDF: highlighter and pen ink over a lecture PDF, exported banner">
  &nbsp;
  <img src="screenshots/plus.png" width="30%" alt="Plus menu: Handwritten note, Import PDF, Link file / Embed in note">
  &nbsp;
  <img src="screenshots/templates.png" width="23%" alt="Template picker: Blank, Ruled, Grid, Dots">
  &nbsp;
  <img src="screenshots/folder.png" width="23%" alt="First-run folder chooser explaining plain .bnote files and Syncthing">
  &nbsp;
  <img src="screenshots/highlight.png" width="23%" alt="Highlighter selected with its own palette and sizes">
</p>

These are offscreen renders from the Linux build of the same `bn.draw`/`bn.on` UI that ships in
the APK (`--demo <state> --headless-render out.png --frames 2`).

## What works in v0.3.0

- **Library and notebooks.** Grid of notebook covers, page and notebook counts, empty library
  state, template picker with Blank / Ruled / Grid / Dots, add pages, page navigation.
- **Vector ink.** Pen and highlighter strokes store sampled points with pressure; eraser removes
  whole strokes; 40-step undo/redo per page; zoom (50–3200%), pan (drag with a finger on Android,
  mouse drag on desktop), fit reset. Strokes are smoothed with midpoint quadratic Béziers and a
  low-pass pressure curve; committed page geometry is memoized so live writing only rebuilds the
  stroke under the pen. Ink stays crisp at every zoom because strokes are redrawn from points.
- **Stylus support.** On Android the patched host forwards `MotionEvent` pressure and tool type:
  pressure changes pen width, the stylus eraser button erases, finger drags pan instead of
  drawing, and a stylus landing while a finger/palm is down cancels the finger stroke. Palm
  touches reported as `TOOL_TYPE_PALM` are ignored. Desktop uses a constant 0.55 pressure.
- **Plain-file storage v2 and Syncthing.** One `.bnote` ZIP archive per notebook in the chosen
  folder: `notebook.json` metadata, one DEFLATE-compressed `pages/NNNNN.ink` per page, optional
  `embedded.pdf`. Opening the library inflates metadata only; opening a page inflates that page
  only; saving keeps untouched compressed entries byte-for-byte and rewrites metadata + loaded
  pages. Android writes through the persisted SAF tree permission; Linux writes atomically.
  Opening the library reloads the folder, so edits synced from another device appear.
- **PDF notebooks.** Every `.pdf` in the notes folder that no notebook references yet becomes a
  PDF-backed notebook (one ink page per PDF page) whose logical page size matches the PDF's
  first page (landscape/Letter PDFs are not squished). **Import PDF** from the "+" menu copies
  a PDF into the folder (Android system picker, Linux `zenity` picker or `--import-pdf FILE`).
  Choose **Link file** (ordinary sibling `.pdf`) or **Embed in note** (stored uncompressed as
  `embedded.pdf` inside the `.bnote` ZIP; the note keeps working without the sibling).
  Pages are rendered by PDFium from the vector source for the current viewport at exactly the
  physical display density; ink is drawn above. During pan/zoom gestures the cached viewport
  texture is transformed by the UI with no PDFium calls; when the gesture settles the visible
  region re-renders at full resolution. Cached PDFium document/page handles are reused.
  **Export** (share icon) writes `<name>-annotated.pdf` beside the notebook: original PDF plus
  every stroke as real PDF path objects (pressure widths for pen, translucent Multiply
  highlighter), so text stays selectable and links survive. Exported `*-annotated.pdf` files
  are not auto-imported as notebooks.
- **Updater.** Same flow as the Set game: GitHub latest release → background download → banner
  with Install; Android uses PackageInstaller, Linux replaces the binary and restarts.
- **Cross-platform + agent control.** Identical UI on Android and Linux. The Linux binary can
  run headless scripts and render PNGs without a display (lavapipe/Vulkan), so agents can drive
  state and inspect screenshots.

## Notes folder and Syncthing

- Android: first launch shows **Choose a notes folder**. Pick a folder in shared storage (for
  example one Syncthing manages). The app keeps read/write permission across restarts.
  `Change` in the library footer opens the picker again; returning home reloads the folder.
  Dropping a `.pdf` into the folder (or tapping the library's PDF button) creates a PDF notebook
  on the next library reload.
- Linux: `~/Bloodnotes` by default, or `--folder DIR`.
- File names are readable slugs plus the notebook id (`lecture-notes-1.bnote`). The file contains
  the title, template, pages, strokes and samples as JSON; a PDF notebook also stores the PDF
  file name and page count. A `.bnote` file copied twice is repaired on load (the duplicate
  gets a fresh id).
- Sync semantics are last-writer-wins per file, as with any file sync. Don't edit the same
  notebook on two devices at the same moment; Syncthing conflict copies are kept as separate
  files.

## Agent control (Linux)

```sh
# render a named demo state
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
```

Commands (`;` or newline separated): `demo <home|editor|highlight|eraser|zoom|page2|grid|dots|templates|empty|folder>`,
`home`, `templates`, `new <blank|ruled|grid|dots>`, `open <index>`, `title <text>`,
`page <n>`, `prev-page`, `next-page`, `add-page`, `tool <pen|highlighter|eraser>`,
`color <i>`, `size <0|1|2>`, `zoom <f>`, `pan <x> <y>`, `undo`, `redo`,
`stroke x,y,p x,y,p ...` (normalized page coordinates + pressure), `erase <x,y>`.
`--save` writes the changed notebook to the folder; `--export-pdf` writes the annotated PDF;
`--dump` prints the in-memory document JSON. `--import-pdf FILE` copies a PDF into the folder
and creates its notebook on load.

## Roadmap

- **v0.3:** PDF text search (PDFium text API) with jump-to-page; share sheet on Android;
  lasso selection; text boxes; notebook rename/delete; partial-stroke eraser; PDF outlines.
- **Later:** images, handwriting OCR, shapes, tape, audio, optional infinite canvas.

## How it is built

```
core/                 bncore — pure Blood model, ink state machine, geometry, UI, demos, agent
  model.blood         Page/Stroke/Notebook/Doc, templates, JSON helpers, folder/PDF helpers
  archive.blood       v2 .bnote ZIP: metadata, lazy per-page compressed entries, embedded PDF
  state.blood         State, Msg, versions, runtime flags (PDF camera signature, notices)
  update.blood        on(State, Msg, Cmds): drawing, erasing, undo/redo, pages, zoom/pan
  layout.blood        fit/zoom/pan geometry and pressure→width
  theme.blood         light paper-first colours and ink alphas
  draw.blood          all screens: library, templates, editor, canvas batches, toolbar, PDF bg
  demo.blood          seeded sample notes and named demo states
  agent.blood         text command language over the same state
  icons.blood, icon_masks.blood   Lucide masks baked at build time by tools/icons
  core_tests.blood    22 host tests
pdfkit/               bnpdf — PDFium bindings (FFI): render viewport → RGBA, export vector ink
  pdf.blood           FFI declarations, render_view (matrix + white compositing), export_doc
  shim/bn_pdf_shim.c  tiny C shim: in-memory FPDF_SaveAsCopy + Multiply blend helper
  package.blood       pinned PDFium 8244 archives (linux-x64, android-arm64)
app/                  bn_android — NativeActivity cdylib
  main.blood          AndroidApp.h exports, folder/PDF load + save, PDF render/export, updater
  android/host/       vendored Blood 0.0.28 C23 host + local patches (HOST_PATCH.md)
  android/java/       UpdateBridge/UpdateReceiver (copied from Set) and StorageBridge/
                      BloodnotesActivity (SAF folder/PDF picker, .bnote/.pdf read/write)
linux/                bn_linux — desktop window, folder/PDF load + save, PDF render/export,
                      updater, agent CLI
site/                 VitePress website
tools/icons/          build-time Lucide → base64 alpha masks (pkg/svg)
examples/             lecture.typ + lecture.pdf sample used in screenshots and CI
scripts/              build-linux.sh, build-apk.sh, build-site.sh, linux-clang
.github/workflows/    CI: test → APK + Linux bundle + site → continuous/tag release → Pages
```

- **Blood side.** The UI is `bn.draw(State, ui.View<Msg>)` and `bn.on(State, Msg, ui.Cmds<Msg>)`
  in pure Blood with no FFI, so tests run on the host. Strokes are drawn as antialiased
  `ui.canvas` capsules, chunked at 240 segments per canvas node; highlights draw under pen ink;
  the paper sheet and its soft shadow are triangles; templates are line/dot segments.
- **Android side.** `ui.android.Surface` turns the scene into draw lists; the vendored C23 host
  runs the `ANativeActivity` loop, renders with Vulkan 1.1 and shapes text through Android's
  `Paint`/`Typeface`. Local host patches (see `app/android/HOST_PATCH.md`): safe-area insets,
  updater bridge, 16 MiB internal store, stylus pressure/tool event kind 204, stylus-priority
  palm handling, and the folder-storage JNI bridge.
- **Android Java shims** are limited to platform work Blood cannot do yet: `UpdateBridge` /
  `UpdateReceiver` (GitHub + PackageInstaller, copied from Set), `StorageBridge` (SAF
  `ACTION_OPEN_DOCUMENT_TREE`, `DocumentsContract` file reads/writes, persisted tree URI) and a
  20-line `BloodnotesActivity` subclass that forwards the picker result. Everything else —
  model, UI, ink, storage format, updater UI, agent — is Blood.
- **PDF side.** `pdfkit` (`bnpdf`) binds PDFium 8244 (BSD/Apache; pinned prebuilt archives
  per target, re-hosted under the `deps-pdfium-8244` prerelease). `render_view` maps the
  camera (notebook/page/zoom/pan/viewport) through `FPDF_RenderPageBitmapWithMatrix` into a
  transparent RGBA buffer, composites the page rect over white and swaps BGRA→RGBA; hosts
  upload it as one texture and re-render only when the camera signature changes. `export_doc`
  creates PDF path objects per stroke (`FPDFPageObj_CreateNewPath`, width/cap/colour, Multiply
  for highlighter), inserts them into the pages, regenerates content and saves a copy through
  a small C shim that wraps `FPDF_SaveAsCopy` into an in-memory buffer.
- **Linux side.** `ui.Window.open` + wgpu-native Vulkan; updater worker in `pkg/http` +
  `pkg/tls`; headless renders via `--headless-render`. The release bundle ships
  `libpdfium.so` next to the binary (patched rpath `$ORIGIN`).

## Build from source

Needs Blood 0.0.28 on `PATH` and Clang 19.

```sh
blood pkg fetch
blood check
blood test                                   # 22 tests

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

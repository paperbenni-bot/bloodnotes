# Bloodnotes

### [**Website & downloads → paperbenni-bot.github.io/bloodnotes**](https://paperbenni-bot.github.io/bloodnotes/)

Handwritten notes that live in **plain files you own**, for Android and Linux, written in
[Blood](https://github.com/anomalyco/blood) (0.0.30).

Every notebook is one `<slug>-<id>.bnote` ZIP archive inside a folder you pick; every imported
PDF is a linked ordinary `.pdf` beside it or embedded inside the archive. On Android the folder
is chosen with the system document picker (storage access framework); on Linux it is a normal
directory (default `~/Notes`, or `~/Bloodnotes` if that folder already exists). Point both at a Syncthing folder and your notes sync between
tablet and desktop without an account or a cloud. Ink is stored as vector strokes, so it stays
sharp at every zoom level; PDF pages are rendered from the original vector PDF (PDFium) and
exported as a copy of the original PDF with ink added as real vector path objects.

## Download

| | |
|---|---|
| **Website (start here)** | **https://paperbenni-bot.github.io/bloodnotes/** |
| **Android APK (v0.21.0, arm64-v8a, Android 9+)** | [bloodnotes-0.21.0.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.21.0.apk) |
| **Linux single file (v0.21.0, x86_64)** | [bloodnotes-0.21.0-linux-x86_64](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.21.0-linux-x86_64) |
| **Linux bundle (v0.21.0, x86_64)** | [bloodnotes-0.21.0-linux-x86_64.tar.gz](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.21.0-linux-x86_64.tar.gz) |
| **Changelog** | [CHANGELOG.md](CHANGELOG.md) |
| **All releases** | https://github.com/paperbenni-bot/bloodnotes/releases |
| **Continuous build of `main`** | https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous |

APK and Linux files carry the version in their names, so successive downloads no longer
overwrite or collide in your Downloads folder. The unversioned `bloodnotes.apk` /
`bloodnotes-linux-x86_64` names remain published as legacy aliases only so phones running
v0.2.1 can still find the next update.

**Upgrading from v0.2.1 or earlier:** those builds were signed with a different throwaway CI
key, so Android will refuse to install over them — uninstall once. Every release from v0.2.2
on uses the same release signing key, so in-app updates work from v0.2.2 onward.

Linux: the single `bloodnotes-0.21.0-linux-x86_64` download is self-contained (PDFium is
embedded and extracted to a per-user cache on launch); the `.tar.gz` contains the same
single binary. The in-app updater replaces that one executable, so no sibling `libpdfium.so`
is needed or moved around. CI also builds a versioned AppImage
(`bloodnotes-<version>-linux-x86_64.AppImage`): it embeds the real binary and
`libpdfium.so` directly in its AppImage filesystem, so it foregoes the self-extracting
launcher/cache wrapper, and the in-app updater replaces the original `.AppImage` file (not
the read-only mount) when an update is installed.

## Release history

See [CHANGELOG.md](CHANGELOG.md) for release notes and the version-by-version history.

## Screenshots

<p align="center">
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/home.png" width="30%" alt="Notewise-inspired Notes library with search, folders and rendered note thumbnails">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/editor.png" width="30%" alt="Editor: ruled page with variable-width ribbon ink and highlighter, color and size options, toolbar">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/zoom.png" width="30%" alt="Zoomed page with vector ink staying sharp">
</p>
<p align="center">
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/pdf.png" width="30%" alt="Annotated PDF: highlighter and pen ink over a lecture PDF, exported banner">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/plus.png" width="30%" alt="Plus menu: New note, New folder, Import PDF, Link file / Embed in note">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/stress.png" width="30%" alt="Stress demo: 2,500 strokes rendered through the tiled ink cache">
</p>
<p align="center">
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/live.png" width="30%" alt="Live wet stroke with split head/tail and fading predicted tail">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/pages.png" width="30%" alt="Continuous PDF pages stacked vertically with full-resolution neighbour pages, side scrubber and active-page ink">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/templates.png" width="23%" alt="Template picker: Blank, Ruled, Grid, Dots">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/folder.png" width="23%" alt="First-run Notes folder chooser explaining plain .bnote files">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/highlight.png" width="23%" alt="Highlighter selected with its own palette and sizes">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/settings.png" width="23%" alt="Settings sheet: Notes folder, update check, website and version">
</p>
<p align="center">
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/text.png" width="30%" alt="Text tool: inline wrapped text editing on a ruled page with caret and Done/Delete options">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/search.png" width="30%" alt="Search: PDF text search results with page snippets and tap-to-jump">
  &nbsp;
  <img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/page-grid.png" width="30%" alt="Pages sheet: virtualized thumbnail grid with per-page rename and delete">
</p>

These are offscreen renders from the Linux build of the same `bn.draw`/`bn.on` UI that ships in
the APK. They live in the separate [paperbenni-bot/assets](https://github.com/paperbenni-bot/assets)
repository under `bloodnotes/` so screenshot churn doesn't bloat this repository; they are
refreshed only for major visual releases, not for every app release.

## What works

- **Library, folders and thumbnails.** A Notewise-inspired home with search, one mixed grid of
  nested folders and notes, cover-cropped first-page thumbnails on fixed-height cards (text above,
  long titles shrink only the preview), ••• note/folder action sheets, rename/delete notes, and a
  Settings sheet for the Notes folder, updates, website and the Linux X11/XWayland ↔ native-Wayland window toggle (grayed out on Android). Folders create inside the current
  folder, navigate with tappable breadcrumbs or back to any ancestor, show subfolder counts,
  move with notes via full paths, and delete recursively (descendant notes move to the parent).
  Folders can be moved into/out of other folders from their action sheet (cycles rejected),
  and the compact responsive grid fits up to eight columns on large tablets.
  New notebook setup asks for a name and shares one paper builder with the page dialogs:
  Blank / Ruled / Grid / Dots / Music templates, per-template density (sparse/normal/dense
  spacing), A4 / A5 / A6 / Letter / Legal / B5 page sizes and portrait/landscape orientation.
  Every page stores its own template, density and size, so mixed documents work naturally:
  retroactively edit a single page's style from the Pages sheet, and PDFs with differently sized
  pages keep each page's aspect ratio on screen, in thumbnails, in the page manager and in
  exported PDFs. The Pages sheet adds pages at the end, beginning or before the current page as
  a duplicate of the current page or any template, preselecting the current page's template,
  density and size, and cycles Single / Vertical / Horizontal page layouts (PDFs default to
  vertical continuous; layout choice persists per notebook).
- **Vector ink and drawing tools.** Pen and highlighter strokes store sampled points with
  pressure; the eraser has **Whole** (red preview of target strokes, removed on release) and
  **Partial** (splits/trims strokes around the eraser disc with live preview) modes in the
  options pill; 40-step undo/redo per page; zoom (50–3200%), pan (finger drag when fingers
  scroll, two-finger pan, trackpad scroll or mouse wheel), fit reset.
  Settled highlighter strokes are rasterized as a max-coverage union per stroke so curves and
  overlaps stay one clean alpha layer. **Shapes:** Line, Ellipse, Rectangle and Triangle tools
  render a live drag preview; closed shapes commit with both an outline colour and an optional
  fill colour (rendered in ink tiles/thumbnails and exported as PDF fill paths). **Selection:** Lasso and
  Rectangle select tools tint selected strokes and text boxes with a bounding box, eight
  compact scale handles (corners + side midpoints) and a rotate knob. Scaling anchors the
  opposite corner/edge; corner handles scale freely with a 12° diagonal aspect snap, side
  handles scale one axis, and the `Aspect` chip locks the ratio. Drag inside to move, drag a
  handle to scale, drag the knob to rotate strokes and text boxes, all committed as one undo step and
  clamped to the page (in continuous layouts, dragging past a page edge hops the selection to the
  adjacent page once it fits entirely there, with one two-page undo step); use the icon-only Delete
  button (with hold tooltip) in the options pill
  to remove the selection. A three-dot button above the middle of the selection opens a reusable
  pie menu immediately on press: release quickly to keep it open for click-to-choose, or slide
  off/hold to switch to drag-direction mode and release on an entry; while holding, a soft cone
  gradient from the center follows the finger. Selection actions include Copy, Duplicate and Cut
  (and Paste from the canvas context menu); Duplicate/Cut/Paste are single undo steps, and
  Duplicate/Paste offset/select the new copies. Entries are circles or labeled pill buttons with
  a center hub; more than 8 entries fall back to 3 upper bubbles plus a context-menu list, and
  the rotate knob sits at the selection's top-right corner. On empty canvas, press and hold for
  a single-entry Paste pie, single finger tap (confirmed after the double-tap window) toggles
  the UI, and double finger tap toggles 2x zoom at the tapped point. Hiding the UI keeps
  width-limited content in place and extends the canvas behind system bars/notch. Selected ink and text can be recolored from the stroke palette (outline
  swatches), and selected closed shapes can be filled/refilled or switched back to No fill from
  the adjacent fill palette; each change is a single undoable edit. Strokes are filled variable-width ribbons with Catmull-Rom centrelines and adaptive
  tessellation. Committed ink is rasterized into tiles; the live stroke is drawn as GPU triangles.
  The top bar has Back, Search, a four-square Pages button (page manager) and a three-dot
  document menu (Export annotated PDF, Rename, Move to folder, Delete). The zoom pill is
  transient: it appears above the bottom bar with the current page number and zoom controls after
  scroll/zoom/page activity and fades out 1.2 s after the last pan, fling, pinch or navigation;
  tapping the page number opens a numeric page-jump dialog. Desktop zooms with Ctrl/Cmd + wheel
  or Ctrl/Cmd + `=` / `-` / `0`. The Pages button opens a virtualized scrollable grid of real
  cached page thumbnails (tap to jump, rename, restyle, delete, add, cycle layout) with pure-Blood kinetic
  touch scrolling on Android; only visible pages are rendered/cached and persistent per-page
  cache files make warm opens instant, and previews render asynchronously on the background
  worker while the grid scrolls. Two-finger pan and zoom work simultaneously, with pinch
  deadzone filtering so parallel two-finger scrolling never jitters the zoom. On Android, tapping
  Search or any dialog text field opens the system keyboard through the hidden-EditText IME
  bridge with selection and caret sync (the page-jump field opens the numeric keyboard).
- **Text tool.** The **T** toolbar button places editable text boxes on any page: tap empty
  space to create, tap a box to edit it inline using pkg/ui's real multiline `View.editor` /
  `SharedDocument` (native 2D caret/selection, selection shortcuts, clipboard, undo/redo, IME
  preedit and Enter newlines), with colour/size in the options pill and Done/Delete beside
  them. Drag the width handle on the right edge of the active box to change its wrap width
  (height follows the wrapped text, font size stays fixed); a tap outside commits/dismisses
  the edit before a second tap starts a new box. Android's hidden-EditText bridge runs in
  multiline mode for page boxes and keeps the UTF-16 selection in sync. Text boxes are
  selectable, movable, scalable, rotatable and deletable with the selection tools. One
  host-measured layout model wraps text for the editor, bbox/hit
  testing/transforms, thumbnails/page previews and annotated PDF export; text draws crisp with
  the real UI font at every zoom and exports as real selectable PDF text. On Linux, editing a
  rotated box opens it upright and restores its angle on commit.
- **Search.** The home top bar searches the whole library and the editor search button (left
  side of the top bar, immediately right of Back) searches the open notebook. Matches cover notebook/page
  titles, typed text boxes, archived page text and PDF text extracted via PDFium; matching
  pages list a snippet and tapping one jumps to that page. Home and editor result lists share
  pure-Blood kinetic scrolling with the page manager, so touch drags/flings coast smoothly.
  Extraction is incremental on host ticks with per-notebook caches keyed by revision.
- **Editable palettes and color picker.** The toolbar color dots are user-chosen palettes
  (stroke, highlighter and shape-fill defaults with editable slots) saved in `library.json`.
  Tapping an unselected swatch selects it; tapping the selected swatch again opens a color
  picker (saturation/value square, hue bar, old/new preview, hex value) to replace that slot.
  Shape tools show an outline-only stroke palette and a filled fill palette (with a No fill
  swatch); selected shapes reuse both palettes for recolor/refill.
- **Touch modes, toolbar scrolling and chrome.** The bottom toolbar's **finger toggle** switches
  fingers between scrolling (default) and drawing/erasing with the active tool, so phones
  without a stylus can draw with a finger again. The **stylus toggle** appears only after a
  real stylus or eraser tip is detected and independently switches the stylus between drawing
  (default) and scrolling. When the toolbar contents no longer fit a narrow screen (including
  after the stylus toggle appears) the pill clips and scrolls horizontally by drag or wheel
  with clamped offsets and kinetic fling; the options pill scrolls the same way when shapes
  or selections expose two palettes; hover/hold tooltips follow the scrolled buttons and
  button hit targets remain accurate. Holding any tool button (finger, stylus, pen, highlighter,
  eraser, text, shapes, select, undo/redo, subtools, Delete and top-bar actions) shows a
  reusable hold tooltip anchored at that button, and desktop hover tooltips include the
  keyboard shortcut. Linux tool shortcuts: P/H/E/T/S/V/G (G toggles finger draw/scroll,
  Shift+G toggles stylus draw/scroll), L/O/R/Y, Q/W, Shift+E, Ctrl+F, Ctrl+Z/Ctrl+Shift+Z and
  Delete/Backspace. Fingers scroll by default for non-text tools (the text tool still lets a
  scrolling finger tap/edit text boxes); two-finger pan/zoom always works. A single finger tap
  toggles all editor chrome; on Android hiding chrome also enters immersive fullscreen (status
  and navigation bars hidden); 100% fit uses the newly available content area while chrome is
  hidden and shrinks back when it returns, with ink/camera staying aligned to the same
  geometry. Continuous layouts get a full-height right-edge page scrubber (top = first page,
  bottom = last) that fades out 2.5 s after activity. The page indicator opens a **Pages**
  sheet for jumping to, renaming and deleting pages (paper or PDF, with stable PDF page
  mapping) and grows for 100+ pages instead of truncating.
- **Stylus support.** On Android the patched host forwards `MotionEvent` pressure/tool type,
  consumes every coalesced historical sample in time order, pressure changes pen width, the
  stylus eraser button erases, and a stylus landing while a finger/palm is down cancels the
  finger stroke. Holding the stylus barrel button (primary or secondary) temporarily turns the
  pen into an eraser (even mid-stroke) and releasing it returns to the selected pen/highlighter.
  Palm touches reported as `TOOL_TYPE_PALM` are ignored. Fingers scroll by default and can be
  switched to draw/erase with the finger toggle; the stylus draws/erases by default and its
  toggle (revealed only after a real stylus is detected) switches it to scroll. On Linux, desktops default to X11/XWayland (Settings has a Native Wayland
  toggle, grayed out on Android, that warns native Wayland touch/tablet/pinch is still upstream
  issue [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968)). Under X11,
  `linux/host_linux.c` uses XInput 2.4 raw events for tablet pressure, pen/eraser tool type
  and barrel buttons without raw input permissions, with readable evdev tablet devices
  (`/dev/input/event*`, udev/logind ACL or `input` group) as a fallback for native Wayland or
  old X servers. Without tablet data, mouse/touchpad input uses 0.55 pressure. Touchscreens pan
  with one finger through X11 pointer emulation and pan/pinch with two fingers through raw
  touch; trackpad pinch uses XI 2.4 pinch gestures and horizontal two-finger swipes use scroll
  valuators. Native Wayland has no touch, tablet or pinch support in `pkg/ui` yet, so the
  settings switch shows a warning and links the upstream issue.
- **Desktop/Linux parity audit.** Model/UI/ink/state/agent and host orchestration are shared:
  both hosts call the same `bn`/`bnhost` code, and `hostkit/runtime.blood` owns the archive/page
  loader, folder-load and save flows, PDF open/export, search indexing, home/page thumbnail
  generation and lazy-page followups through inline host callbacks. Platform crates keep only
  real platform differences: SAF/JNI vs filesystem and zenity, Android IME/system-bars/raw
  touch vs Linux X11/XWayland + XInput 2.4 input bridge/window backend selection, and update
  installation (Linux AppImage / self-contained launcher updater vs Android `UpdateBridge`
  Java shim for HTTP + `PackageInstaller`). Linux additionally supports mouse-wheel and two-finger scrolling
  across the app, horizontal two-finger pan, Ctrl/Cmd+wheel or pinch zoom, tool shortcuts
  (P/H/E/T/S/V/G, Shift+G for stylus mode, L/O/R/Y, Q/W, Shift+E), hover shortcut tooltips, Cmd/Ctrl+Z /
  Cmd/Ctrl+Shift+Z undo/redo, Esc back and Delete/Backspace selection delete.
- **Plain-file storage v2 and Syncthing.** One `.bnote` ZIP archive per notebook in the chosen
  folder: `notebook.json` metadata, one DEFLATE-compressed `pages/NNNNN.ink` per page (including
  optional page title), optional `embedded.pdf`, plus a shared `library.json` for folder
  definitions, notebook→folder assignments and the user's editable color palettes. Opening the library inflates metadata only;
  opening a page inflates that page only; saving keeps untouched compressed entries
  byte-for-byte and rewrites metadata + loaded pages. Home thumbnails are cached outside the
  notes folder (Linux `~/.cache/bloodnotes/thumbs`, Android app-private `thumbs/`) so they do
  not sync or clutter the folder. Android writes through the persisted SAF tree permission; Linux writes atomically.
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
  resolution. Because rendering is asynchronous, only the current page's viewport texture is
  drawn (transformed while its camera is older than the view) and a previous page's texture is
  never stretched across the stage, so zooming or scrolling does not flash the wrong page.
  Cached PDFium document/page handles are reused. Full-page PDF renders at the current zoom
  DPI are prefetched for the active and all visible pages (plus adjacent neighbors when capacity
  allows, up to 2048 px) while scrolling/flinging, active page first and ahead of low-res
  neighbor thumbnails, uploaded at most one texture per frame and shown immediately as
  page-anchored images until the settled crisp viewport render arrives. **Export** (top-right editor button, disabled for paper-only notes)
  asks where to save: Android opens the system `ACTION_CREATE_DOCUMENT` save picker and desktop
  uses a zenity save dialog; `--export-pdf` remains the automatic CLI path. The exported
  `<name>-annotated.pdf` contains the original PDF plus every stroke as real PDF path objects
  (pressure widths for pen, translucent Multiply highlighter) and every text box as real PDF
  text objects, so text stays selectable and links survive. Search extracts page text with
  PDFium to find and jump to matching pages. Exported `*-annotated.pdf` files are not
  auto-imported as notebooks.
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
2. **Model a stroke as a filled ribbon.** `core/ink/ink.blood` fits a centripetal Catmull-Rom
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
4. **Dry ink is tiled.** `core/ink/cache.blood` rasterizes committed strokes with the same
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
   - page or zoom change (and first open): old tiles are released and the visible grid is
    rebuilt from budgeted 128 px previews upgraded to full tiles under the frame budget.
   The cache is sized to `visible_grid + 8` (never evicting tiles claimed by the current frame);
   the spatial index for a page is kept across zoom changes and updated incrementally; blank
   tiles skip raster/upload entirely.
   In continuous layouts every visible page keeps its own tile cache; once scrolling settles,
   each visible page upgrades to full-resolution tiles at the current zoom/DPI, and zooms swap
   from the previous grid to the new full grid atomically (one layer, no preview-under-tile
   ghosting). A **kinetic fling** layer lives in the same pure-Blood core and mirrors Android's native
   scrolling physics: release velocity comes from Android's LSQ2 velocity tracker (100 ms
   horizon, 40 ms pointer-stop detection, 50–8000 dp/s clamp) and motion follows
   `OverScroller`'s cubic deceleration spline with `SPLINE_TIME` edge-duration adjustment. It
   cancels on touch/pinch/navigation, respects `reduce_motion`, and stays in gesture-preview
   mode until it settles on the active page. PDF rasterization (viewport, low-res sheet,
   continuous-page thumbnails) runs on a background POSIX worker thread in the `bnpdf` C shim;
   the UI thread only polls and uploads finished textures, so scrolling does not block on
   PDFium.
5. **Panning uses preview tiles + frame budget.** A pure pan starts baking missing tiles as
   128 px previews immediately (16× fewer pixels than a full tile, uploaded in the same image
   slot) and upgrades them to 256 px within a 4 ms per-frame CPU budget; the host keeps ticking
   while previews remain (`tile_pending`). Android runs tile preparation once per rendered frame,
   not per historical pointer sample. Pinch zoom keeps the old grid scaled for the gesture; on
   settle the old grid becomes a single fallback layer while the replacement full-resolution
   grid builds behind it (one-frame CPU budget) and swaps atomically.
6. **Frames cost O(visible tiles), not O(vectors).** The editor draws a grid of tile images inside
   a page-clipped box (positioning uses non-negative padding plus Start/End alignment, so zoomed/
   panned pages can sit at negative offsets). Ink caches are per visible page: continuous layouts
   show previews/thumbnails while moving, then render full-resolution ink tiles at the current
   zoom/DPI for every visible page after settle, with exactly one ink layer per page (never a
   preview under tiles).
7. **Lazy pages and PDFs.** `.bnote` v2 pages are independently compressed and inflated on
   demand for all visible pages; PDFium document/page handles are cached; the active page renders
   its exact viewport on settle, while full-page PDF textures for visible pages are prefetched
   in the background during kinetic scrolling and shown as soon as ready.

**Measured on this Linux headless machine (lavapipe software Vulkan, 411×860@2x, cold process
including start-up):**

| State | Strokes / points | Time |
|---|---|---:|
| `--demo home` (baseline start-up) | 0 | 0.28 s |
| `--demo stress` (tiled) | 2,500 / 30,000 | 0.49 s |
| `--demo flood` (tiled) | 10,000 / 120,000 | 0.71 s |
| `--demo flood --size 800x1280 --exec "zoom 4"` (88 tiles) | 10,000 / 120,000 | 1.24 s |
| `--demo flood` at zoom 8, 40 simulated pan increments with preview tiles | 10,000 / 120,000 | 0.72 s |
| dense PDF page with 10,000 strokes, zoom 8, 40 pan increments (preview tiles) | 10,000 / 120,000 | 0.69 s |
| same PDF, 40 pans forcing synchronous full-tile baking | 10,000 / 120,000 | 1.54 s |
| continuous vertical scroll across a 3-page PDF (35 pan steps) | 3 PDF pages | 0.39 s |
| `--demo flood --no-tiles` (old-style full vector mesh) | 10,000 / 120,000 | ~3.0 s |

**Honest limits:** the ribbon tessellation runs on the CPU (one GPU triangle batch, not a
geometry shader); highlighters are still translucent source-over while wet (the GPU path has
no multiply/union blend mode), but settled dry tiles/previews/thumbnails composite each
highlighter stroke as a max-coverage union so curves and self-overlaps stay one clean alpha
layer (the exported PDF uses Multiply); preview tiles are deliberately soft while panning and
sharpen after you stop; non-active pages in continuous layout show previews/thumbnails while
scrolling and upgrade to full-resolution ink tiles (and background full-page PDF renders) after
settle; full-resolution tile caches are kept per visible page and reused when pages become
active at the same zoom; during pinch zoom-out old ink tiles may still show un-cached margins
in single-page layout until new full-resolution tiles swap in; Android motion prediction is our
own kinematic extrapolation rather than the AndroidX/system predictor; partial erasing renders
the active page from its live vector ink while dragging and rebuilds tiles on release; and on Linux
native Wayland (opt-in via Settings) still has no touch, tablet or touchpad-pinch support in
`pkg/ui` (upstream [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968));
the default X11/XWayland path provides them through the app's XInput 2.4 bridge.

## Notes folder and Syncthing

- Android: first launch shows **Choose a notes folder**. Pick a folder in shared storage (for
  example one Syncthing manages). The app keeps read/write permission across restarts.
  `Change` in the library footer opens the picker again; returning home reloads the folder.
  Dropping a `.pdf` into the folder creates a PDF notebook on the next library reload.
- Linux: `~/Notes` by default (`~/Bloodnotes` is used when that legacy folder already exists),
  or `--folder DIR`.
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

Commands (`;` or newline separated): `demo <name>`, `home`, `templates`, `new <blank|ruled|grid|dots|music>`,
`paper-name <text>`, `paper-settings <template> <density 0-2> <size> <portrait|landscape>`, `paper-create`,
`add-page-with <template|duplicate> <density|-> <size|same> <portrait|landscape>`, `edit-page-style`,
`open <index>`, `title <text>`, `page <n>`, `prev-page`, `next-page`, `add-page`,
`tool <pen|highlighter|eraser|line|ellipse|rect|triangle|lasso|select-rect|text>`, `shape x0,y0,x1,y1`, `triangle x0,y0,x1,y1`, `eraser-mode <whole|partial>`,
`select-rect x0,y0,x1,y1`, `select-lasso x0,y0,...`, `delete-selection`, `color <i>`, `fill-color <i>`, `palette <pen|hl|fill> <i> <RRGGBB>`, `picker [pen|hl|fill]`, `size <0|1|2>`, `zoom <f>`, `pan <x> <y>`,
`layout <single|vertical|horizontal>`, `gesture-pan <dx> <dy>`, `gesture-end`, `undo`, `redo`, `doc-menu`, `page-jump`, `add-page-menu`, `zoom-hint`,
`stroke x,y,p x,y,p ...` (normalized page coordinates + pressure), `erase <x,y>`, `finger` / `stylus` / `stylus-seen` (mode toggles and detection), `scroll <pages|home-search|editor-search|toolbar|options> <dy>`.
`--save` writes the changed notebook to the folder; `--export-pdf` writes the annotated PDF;
`--dump` prints the in-memory document JSON without opening a window. `--import-pdf FILE` copies
a PDF into the folder and creates its notebook on load; `--embed-pdf` embeds it in the archive.
`--preview-zoom R` / `--preview-pan DX,DY` leave a gesture active for the final render;
`--exec-live "cmds"` runs commands one-by-one after opening the window and refreshes the tile,
preview and PDF-thumb caches between them; `--no-tiles` forces the vector fallback renderer;
`--size WxH` sets the logical viewport (e.g. `--size 800x1280` at 2× = 1600×2560 physical, which
shows 88 tiles at 400% zoom). `gesture-pan`/`gesture-end` let agent scripts simulate a live pan
gesture (preview tiles + catch-up) without a touch screen.

## Roadmap

- **Next** — share sheet on Android; PDF outlines/bookmarks; richer text fonts; moving ink
  tile rasterization off the UI thread; native Wayland touch/tablet/pinch once `pkg/ui`
  resolves [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968).
- **Later** — true multiply-blended wet highlighter rendering; images; handwriting OCR; tape;
  audio; optional infinite canvas; hand-drawn scribble-to-fill shapes.

## How it is built

```
core/                 bncore — pure Blood model, state, ink, UI, demos, agent, tests
  model.blood         Page/Stroke/Notebook/Doc, folders, library.json model, templates, shape/fill codes
  palette.blood       editable palettes, RGB/HSV picker state and color conversions
  archive.blood       v2 .bnote ZIP, lazy page inflate helpers, PDF import archive helper
  state.blood         domain state structs (view/input/history/pdf/ink/host/update) + helpers
  layout.blood        fit/zoom/pan geometry, continuous layout scroll, side-scrubber mapping, limits
  thumbs.blood        shared note/page thumbnail geometry, RGBA cache encoding, paper+ink rasterizer
  page_mgr.blood      page-manager grid metrics, visible-page virtualization, kinetic scroll
  pie.blood           reusable pie menu state, catalog, geometry, hit-testing and actions
  updater.blood       release tag parsing/comparison
  paper.blood         shared paper-pattern geometry (ruled/grid/dots/music) for canvas + thumbs
  edit/
    update.blood      Msg dispatcher; thin arms call domain handlers below
    navigation.blood  notebook create/open/back, layout switching and editor-entry reset
    pointer.blood     pointer press/move/release state machine and canvas tap/hold/zoom gestures
    drawing.blood     stroke capture and eraser geometry/commit operations
    history.blood     undo/redo page snapshots and history stack helpers
    page_actions.blood   page-manager, page jump, add/edit page and page deletion flows
    paper_actions.blood  new-notebook and paper-builder message handlers
    library_actions.blood   folders, note overlays, dialogs and agent folder commands
    input_actions.blood  wheel, scrubber, zoom and cancel handlers
    hints.blood       transient zoom pill/scrubber timers and chrome toggling
    shapes.blood      line/ellipse/rectangle/triangle parametric outline+fill stroke generation
    selection.blood   lasso/rect hit-testing, bbox/clear, selection recolor/refill/copy/cut
    fling.blood       Android LSQ2 velocity + SplineOverScroller decay, host tick scheduling
    gesture.blood     two-finger pan/zoom end/settle helpers
  ink/
    ink.blood         Catmull-Rom variable-width ribbon tessellation, caps, AA fringe, live
                      split head/tail, GPU triangle conversion
    raster.blood      CPU triangle rasterizer and sRGB RGBA8 tile encoder
    index.blood       per-page 48 pt spatial stroke index and conservative stroke bbox
    cache.blood       page-anchored 256 px dry-ink tiles, incremental append, LRU, visible grid
    previews.blood    low-res full-page ink previews for continuous-layout neighbours
  ui/
    draw.blood        top-level screen dispatcher
    editor.blood      editor screen composition: page stage, tiles, PDF/ink/text/live input
    editor_bars.blood    top/bottom bars, zoom pill, side scrubber, tooltips and shortcuts
    editor_controls.blood  options pill, bottom toolbar, palettes, size chips and mode toggles
    editor_canvas.blood  canvas layer draw helpers, selection overlay and memo stamps
    editor_overlays.blood  page manager, page/document dialogs, colour picker and search panel
    keys.blood        canonical focus/IME key paths shared by UI and hosts
    pie_ui.blood      selection trigger, animated pie entries/hub/cone and overflow list
    home.blood        library, empty state, folder gate, "+" menu and settings
    templates.blood   shared paper builder UI, previews and new-notebook screen
    widgets.blood     shared buttons, pills, banners, modal dialogs and positioned boxes
    theme.blood       compile-time palette constants and colour helpers
    icons.blood, icon_masks.blood   Lucide masks baked at build time by tools/icons
  agent.blood         text command language over the same state
  demo.blood          seeded sample notes, stress/flood/live states
  tests/              domain-split pure-Blood host tests (108 tests)
pdfkit/               bnpdf — PDFium FFI + C shim: global PDFium mutex, background render
                      worker (viewport/low-res/thumbnails), export vector ink over PDF pages
                      (takes bn.Page directly; appends paper pages as new PDF pages)
hostkit/              bnhost — shared host runtime: runtime.blood owns callback-driven archive/
                      page loading, folder load/save, PDF open/export, search indexing and
                      home/page thumbnail flows used by both hosts; host.blood/pdf helpers own
                      async PDF request/poll/upload, low-res gesture sheet, continuous thumbs,
                      idle hi-res neighbour prefetch and shared thumbnail builders
app/                  bn_android — NativeActivity cdylib
  main.blood          AndroidApp.h exports, folder/PDF load + save, updater bridge, event loop
  android/host/       vendored Blood 0.0.30 C23 host + local patches (HOST_PATCH.md)
  android/java/       UpdateBridge/UpdateReceiver (copied from Set) and StorageBridge/
                      BloodnotesActivity (SAF folder/PDF picker, .bnote/.pdf/.json read/write,
                      delete note)
linux/                bn_linux — desktop window, folder/PDF load + save, agent CLI, headless,
                      host.blood + host_linux.c (XInput2 bridge + evdev fallback + window-size sync),
                      settings.conf toggle for X11/XWayland vs native Wayland
site/                 VitePress website
tools/icons/          build-time Lucide → base64 alpha masks (pkg/svg)
examples/             lecture.typ + lecture.pdf sample used in screenshots and CI
scripts/              build-linux.sh, build-appimage.sh, build-apk.sh, build-site.sh,
                      pack_linux.py, linux-clang
.github/workflows/    CI: test → APK + Linux binary/tar/AppImage + site → continuous/tag release → Pages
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
  per target, re-hosted under the `deps-pdfium-8244` prerelease). Because PDFium is not
  thread-safe, all calls go through a global mutex in the C shim; viewport, low-res sheet and
  thumbnail rasterization run on a dedicated POSIX worker thread that owns its document/page
  handles and maps the camera (notebook/page/zoom/pan/viewport/page size) through
  `FPDF_RenderPageBitmapWithMatrix`, composites the page rect over white and swaps BGRA→RGBA.
  The UI thread submits jobs, polls completions and uploads finished textures. `export_doc`
  creates PDF path objects per stroke
  (`FPDFPageObj_CreateNewPath`, width/cap/colour, Multiply for highlighter), inserts them into
  the pages, regenerates content and saves a copy through a small C shim that wraps
  `FPDF_SaveAsCopy` into an in-memory buffer.
- **Linux side.** `ui.Window.open` + wgpu-native Vulkan; updater worker in `pkg/http` +
  `pkg/tls`; headless renders via `--headless-render`. `scripts/build-linux.sh` packs the
  compiled binary and `libpdfium.so` behind `linux/launcher.c` into one self-contained
  executable; the launcher extracts them into a per-user content-addressed runtime cache,
  supplies the library search path and execs the real binary. The real inner binary is also
  patched to rpath `$ORIGIN` when `patchelf` is available, and the updater replaces the outer
  launcher via `BLOODNOTES_LAUNCHER`. `scripts/build-appimage.sh` packages the same real
  binary and `libpdfium.so` into a single AppImage (`AppRun` puts `usr/lib` on
  `LD_LIBRARY_PATH`, no launcher/cache extraction needed); its updater selects the `.AppImage`
  release asset and replaces the file named by the runtime's `APPIMAGE` environment variable.
  `linux/host_linux.c` prefers X11/XWayland
  for WM decorations and adds an XInput 2.4 bridge (tablet pressure/tool/barrel, touchscreen
  pan/pinch, trackpad pinch and horizontal scroll, live Scene viewport size) with an evdev
  fallback; Settings can opt into native Wayland for the next launch (grayed out on Android).
  Shared host flows live in `hostkit/runtime.blood` so Android and Linux do not reimplement them.

## Build from source

Needs Blood 0.0.30 on `PATH` and Clang 19. On Linux the build needs `libxcb-xinput-dev` in addition to the Wayland/XCB/X11 development packages.

```sh
blood pkg fetch
blood check
blood test                                   # 108 tests

# Linux build (fetches PDFium for linux-x64; produces single-file build/bloodnotes-linux
# with intermediates in build/bloodnotes-linux.real and build/libpdfium.so; needs python3
# and a C compiler for the launcher)
./scripts/build-linux.sh

# AppImage from those intermediates (no launcher involved; needs appimagetool on PATH or
# APPIMAGETOOL=/path/to/appimagetool and rsvg-convert or ImageMagick convert for the icon)
./scripts/build-appimage.sh                  # -> build/bloodnotes-linux.AppImage

# Android arm64 APK (needs Android SDK 34, build-tools 35, NDK r27+, JDK; bundles
# libpdfium.so for android-arm64)
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # -> build/bloodnotes.apk

# screenshots (needs Vulkan; lavapipe works headless). Screenshots are NOT stored here: render
# to a temp folder and copy into a paperbenni-bot/assets checkout under bloodnotes/ only when
# intentionally refreshing visuals for a major release.
VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json \
  LD_LIBRARY_PATH=build ./build/bloodnotes-linux --demo editor --headless-render /tmp/editor.png --frames 2
```

Generating icons (only needed when changing the Lucide set):

```sh
cd tools/icons && blood run gen_icons.main > ../../core/ui/icon_masks.blood
```

## Licence and credits

MIT (see `LICENSE`). Icons are [Lucide](https://lucide.dev) (ISC, `third_party/lucide/LICENSE`),
rasterised at build time. Android text and the C23 host are from Blood (MIT, see
`app/android/BLOOD-LICENSE`). PDF rendering/export uses PDFium 8244 binaries from
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (BSD-3-Clause /
Apache-2.0, LICENSE inside the archive). `pkg/ui`, `pkg/motion`, `pkg/image`, `pkg/svg`,
`pkg/http`, `pkg/tls` come from the Blood repository.

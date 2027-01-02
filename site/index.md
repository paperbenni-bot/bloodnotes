---
layout: home
hero:
  name: Bloodnotes
  text: Handwritten notes in plain files
  tagline: A vector-ink notebook for Android and Linux, written in Blood. One .bnote file per notebook and ordinary .pdf files in a folder you choose — point Syncthing at it and your tablet and desktop stay in sync, with no account and no cloud.
  image:
    src: /logo.svg
    alt: Bloodnotes
  actions:
    - theme: brand
      text: Download APK vBNVERSIONTOKEN
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-BNVERSIONTOKEN.apk
    - theme: alt
      text: Download Linux vBNVERSIONTOKEN
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-BNVERSIONTOKEN-linux-x86_64.tar.gz
    - theme: alt
      text: Source on GitHub
      link: https://github.com/paperbenni-bot/bloodnotes
features:
  - title: Ink that stays vector
    details: Every stroke is a filled variable-width ribbon (Catmull-Rom centreline, pressure-driven width, round caps, anti-aliased fringe). Zoom from 50% to 3200% stays crisp, and long wet strokes only re-tessellate their tail while writing.
  - title: Continuous PDF pages, vertical or side by side
    details: PDFs open as a vertical stack of pages — scroll straight through instead of tapping arrows, or drag the full-height right-edge scrubber from first to last page. Idle background rendering prefetches adjacent pages at full resolution so neighbours stay crisp while scrolling. Cycle Single / Vertical / Horizontal from the page pill; the choice is saved per notebook, and tapping any visible page draws right there.
  - title: Your folder, your files
    details: Each notebook is one .bnote ZIP archive in a folder you pick with Android's document picker or pass as --folder on Linux — metadata, one compressed entry per page (inflated only when shown), and optional embedded PDF. Folders live in a shared library.json beside your notes. No database, no lock-in.
  - title: Sync with Syncthing
    details: Use a synced folder and edits made on either device show up on the other. Last writer wins per file; conflict copies stay separate files.
  - title: Stylus-first, shapes, selection and text
    details: Pressure-sensitive pen width, stylus eraser tip and a barrel-button hold-to-erase mode on Android and Linux graphics tablets (XInput 2.4 pressure/tool/barrel bridge on Linux X11/XWayland with evdev fallback), a whole/partial eraser toggle with red whole-object preview and live partial trimming, independent finger and stylus draw/scroll toggles (the stylus toggle appears only after real stylus detection; fingers can draw on phones without a stylus), a bottom toolbar and options pill that clip and scroll horizontally on narrow screens, two-finger pan/zoom and palm handling on Android, touchscreen pan/pinch, trackpad pinch/horizontal scroll and mouse-wheel page scrolling on Linux X11/XWayland, plus window-manager decorations. Linux Settings has a Native Wayland toggle (grayed out on Android) with a warning that touch, tablet and pinch are still pending upstream anomalyco/blood#14968. Draw lines, ellipses, rectangles and triangles from a drag preview; choose editable stroke and fill palettes (tap a selected swatch to replace it in an HSV picker) and recolor/refill selected ink and shapes; lasso- or box-select strokes and text boxes for 8-handle anchored scaling, rotation, free/aspect scaling, move, recolor/refill and icon-only delete with hold tooltips everywhere; desktop hover tooltips show keyboard shortcuts (P/H/E/T/S/V/G, Shift+G for stylus mode, L/O/R/Y, Q/W, Delete); edit wrapped text inline with the T tool using pkg/ui's real multiline editor (native selection shortcuts, clipboard, undo/redo and newlines), drag the active box's right-edge width handle to reflow while height follows the draft, tap outside to dismiss editing before starting the next box, with one measured wrap layout shared by bbox/hit-testing, thumbnails and PDF export, and get clean settled highlighter curves.
  - title: A real notebook, organised
    details: A Notewise-inspired home with tappable nested-folder breadcrumbs, folder moves, compact responsive cards and real cached page thumbnails; global search across titles, typed text and imported-PDF text with jump-to-page results (also in the editor), with kinetic scrolling on home and editor result lists; a virtualized page manager that renders and caches only visible page previews on a background worker and flings with shared pure-Blood physics; continuous layouts keep every visible page sharp with full-resolution ink tiles once settled and show background-rendered full-page PDFs during kinetic scrolling before the crisp viewport settles; blank, ruled, grid and dot templates; 40-step undo/redo; transient zoom and page scrubbers; 100% fit that fills hidden-chrome space; save-as PDF export via the platform picker; an in-app updater.
  - title: Handles scribble-filled pages
    details: Committed ink is cached in page-anchored 256 px tiles, updated incrementally per stroke, indexed spatially and bounded to the visible grid + 8. Panning shows fast 128 px previews upgraded within a per-frame CPU budget; blank tiles are skipped; dense pages up to 100k+ points stay fluid.
  - title: Flick with real inertia
    details: Fast finger flicks hand off to a pure-Blood kinetic fling shared by Android and Linux — Android LSQ2 velocity estimation and SplineOverScroller deceleration match native scrolling distance and duration, with edge clamping, touch-to-stop, and page settling. The same reusable scroll state drives the page manager, home search results and editor search results; two-finger pans fling too, and reduce-motion disables inertia.
  - title: Built in Blood, agent-friendly
    details: Model, ink state machine, screens, updater UI and a text command language are pure Blood. The Linux build renders states headlessly to PNG for agents and tests.
---

## Screenshots

<div style="display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:18px;margin-top:18px">
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/home.png" alt="Library" style="border-radius:18px"><figcaption>Notes library — nested folders and notes in one grid, cover-cropped thumbnails, text above preview</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/plus.png" alt="Plus menu" style="border-radius:18px"><figcaption>Plus menu — new note, new folder, import PDF</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/pdf.png" alt="Annotated PDF" style="border-radius:18px"><figcaption>PDF notebook — highlighter + pen ink, exported as vector PDF</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/editor.png" alt="Editor" style="border-radius:18px"><figcaption>Editor — pressure ink, highlighter, options pill, toolbar with mode toggles</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/tools.png" alt="Shapes and selection" style="border-radius:18px"><figcaption>Drawing tools — line, ellipse, rectangle and triangle, plus 8-handle anchored selection scaling, Aspect lock and icon-only delete</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/text.png" alt="Text tool" style="border-radius:18px"><figcaption>Text tool — inline editing with wrapped draft, caret, and Done/Delete in the options pill</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/search.png" alt="Search" style="border-radius:18px"><figcaption>Notebook search — matching pages with snippets, tap-to-jump and kinetic result scrolling</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/zoom.png" alt="Zoomed ink" style="border-radius:18px"><figcaption>160% zoom — strokes stay sharp</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/templates.png" alt="Templates" style="border-radius:18px"><figcaption>Template picker</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/highlight.png" alt="Highlighter" style="border-radius:18px"><figcaption>Highlighter palette</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/pages.png" alt="Continuous PDF pages" style="border-radius:18px"><figcaption>Continuous vertical PDF pages — prefetched full-resolution neighbours, side scrubber, crisp active page</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/page-grid.png" alt="Page manager grid" style="border-radius:18px"><figcaption>Pages sheet — scrollable grid of real page thumbnails, tap to jump, rename/delete, add page</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/stress.png" alt="Stress demo" style="border-radius:18px"><figcaption>2,500 strokes on one page through the tiled ink cache</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/live.png" alt="Live wet stroke" style="border-radius:18px"><figcaption>Wet stroke: memoized head + live tail + fading predicted tip</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/folder.png" alt="Folder chooser" style="border-radius:18px"><figcaption>First-run Notes folder chooser</figcaption></figure>
  <figure style="margin:0"><img src="https://raw.githubusercontent.com/paperbenni-bot/assets/main/bloodnotes/settings.png" alt="Settings" style="border-radius:18px"><figcaption>Settings — Notes folder, window backend, updates and website</figcaption></figure>
</div>

## Download

- **Android (arm64-v8a, Android 9+):** [bloodnotes-BNVERSIONTOKEN.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-BNVERSIONTOKEN.apk)
- **Linux (x86_64, single self-contained file):** [bloodnotes-BNVERSIONTOKEN-linux-x86_64](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-BNVERSIONTOKEN-linux-x86_64) — PDFium embedded; also available as [`.tar.gz`](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-BNVERSIONTOKEN-linux-x86_64.tar.gz); CI also builds an AppImage (`bloodnotes-<version>-linux-x86_64.AppImage`) with the real binary and PDFium embedded directly, no self-extracting launcher.
- **Older versions / release notes:** [github.com/paperbenni-bot/bloodnotes/releases](https://github.com/paperbenni-bot/bloodnotes/releases) — every release keeps its versioned files, so downloads no longer collide in your Downloads folder.
- **Latest release:** [github.com/paperbenni-bot/bloodnotes/releases](https://github.com/paperbenni-bot/bloodnotes/releases)
- **Continuous build of `main`:** [releases/tag/continuous](https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous)

## Status

vBNVERSIONTOKEN adds editable color palettes with an HSV picker, shape stroke+fill colors with two toolbar palettes, selection recolor/refill, horizontally scrollable bottom pills, independent finger/stylus draw-scroll modes, the Linux X11/XWayland input bridge, a Native Wayland settings toggle with an upstream warning, Linux tool shortcuts and hover shortcut tooltips, 1280×720 desktop windows, fixed text drag previews and kinetic scroll-view wheel fixes:

- **Editable palettes, shape fills and selection recoloring:** the bottom toolbar color dots are user-editable stroke, highlighter and fill palettes stored in `library.json`; tapping an unselected swatch selects it and tapping it again opens an HSV color picker (saturation/value square, hue bar, old/new preview and hex value) to replace that slot. Closed shapes (Ellipse, Rectangle, Triangle) show an outline-only stroke palette plus a filled fill palette with a No fill swatch and render/export both colors. Selected ink and text can be recolored and selected shapes refilled from those palettes as one undoable edit. Both the main toolbar and options pill scroll horizontally with drag or wheel on narrow screens.
- **Finger and stylus modes:** separate finger and stylus draw/scroll toggles replace the old single hand tool; the stylus toggle appears only after real stylus detection, and fingers can draw again on phones without a stylus.
- **Linux X11/XWayland input:** desktop sessions default to X11/XWayland for native minimize/maximize/close decorations. XInput 2.4 on a second XCB connection supplies tablet pressure, eraser tip and barrel buttons without raw input permissions, touchscreen two-finger pan/pinch (single-finger touch via X11 pointer emulation), touchpad pinch zoom and horizontal two-finger scroll; readable evdev devices remain a fallback. X11 ignores non-left button releases so a stylus barrel release no longer ends a stroke.
- **Native Wayland toggle:** Settings → Window has a Native Wayland window switch (default off = X11/XWayland; grayed out on Android), saved to `$XDG_CONFIG_HOME/bloodnotes/settings.conf` with a restart hint. It carries a warning that native Wayland touchscreens, pen tablets and touchpad pinch do not work yet and GNOME draws no window controls, linking upstream [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968).
- **Shortcuts and tooltips:** P/H/E/T/S/V tools, G toggles finger draw/scroll, Shift+G toggles stylus draw/scroll (when a stylus is detected), L/O/R/Y shapes, Q/W selection modes, Shift+E eraser mode, Ctrl+F search, Ctrl+Z/Ctrl+Shift+Z undo/redo, Delete/Backspace selection delete; hover and hold tooltips include the shortcut.
- **Text previews and scrolling:** selected text previews track the selection box during move/scale/rotate; wheel events now scroll the kinetic home/editor search views as well as the page manager and standard scroll views; Ctrl/Cmd+wheel or pinch zooms smoothly.
- **Window defaults:** interactive Linux windows open at 1280×720 unless `--size` is passed; headless renders keep 411×860.
- 85 pure-Blood tests, lint/dead-code clean, 36 Lucide icons bundled, signed APK and Linux build.

v0.14.0 added inline on-page text editing, selection scale/rotate and text selection, shared kinetic search scrolling, async page manager previews, hidden-chrome 100% fit and save-as PDF export.

v0.12.0 focused on page-manager performance and a full set of drawing/selection tools:

- **Virtualized, cached page manager:** the Pages sheet builds only rows intersecting its
  viewport and requests previews only for pages actually visible. Opening it no longer inflates
  the whole archive; visible pages are inflated individually. Preview images persist per page as
  `.bt` files keyed by notebook revision and carrying the page title, so warm opens load visible
  cache hits in one batch and cache misses render at most one page per frame. Offscreen GPU
  previews are evicted past a bounded cache size.
- **Kinetic page-manager scrolling:** page-manager scroll and momentum run in pure Blood using
  the same LSQ2 velocity + SplineOverScroller physics as the canvas; the Android host reports
  drag release/cancel so touch flicks coast and settle at the ends. No native scroll widget and
  no Android minimum-version bump were needed.
- **Shape tools:** Line, Ellipse and Rectangle draw from a live drag preview with pen colour and
  size, committed as sampled pen strokes so undo, erasing, selection, thumbnails and vector PDF
  export all work unchanged.
- **Lasso and rectangle select:** select strokes by freeform loop or marquee; selected strokes
  get an accent tint and bounding box, drag inside the selection to move them (live, clamped to
  the page, one undo step), and use the options-pill Delete button or Back/tap-outside to
  remove or clear.
- **Library/editor foundation from v0.11.0:** nested folders in one mixed grid, cropped fixed-height
  home cards, Android keyboard input via the hidden-EditText IME bridge, combined two-finger
  pan+zoom with pinch jitter filtering, and version-safe website download links.
- 56 pure-Blood tests, lint/dead-code clean, 32 Lucide icons bundled, signed APK and Linux build.

v0.11.0 focused on tactile library and editor polish:

- **Nested folders in one mixed grid:** at every level folders and notes share a single grid
  (folders first, then notes). Create a folder inside another to nest it, use the back arrow to
  walk up, move notes via full paths like “School / Physics”, and delete folders recursively —
  descendant notes move to the parent. Folder cards show note and subfolder counts.
- **Consistent home cards:** first-page thumbnails crop-to-fill a fixed-aspect preview with no
  letterbox bars and no page squashing; text sits above the preview and long titles shrink only
  the preview, never the card height. Thumbnails stay cached per platform and invalidate by
  notebook revision.
- **Page manager grid:** the Pages sheet became a scrollable responsive grid of real page
  thumbnails with current-page border/badge, title chips, tap-to-jump, rename/delete and an Add
  page footer. (v0.12.0 makes previews lazy/persistent and scrolling kinetic.)
- **Android keyboard input:** tapping Search or any dialog field (New folder, Rename) opens the
  system keyboard through a hidden-EditText IME bridge with full text, selection and caret sync.
- **Combined two-finger pan + zoom:** pinch deadzone filtering removes span jitter from parallel
  two-finger scrolling while centroid panning continues during zoom, so pan and zoom happen
  together and vertical two-finger scrolling moves instead of twitching.
- **Website downloads:** version placeholders are resolved from `AndroidManifest.xml` at build
  time and checked, so links always show `bloodnotes-BNVERSIONTOKEN.apk` and the Linux bundle.
- 51 pure-Blood tests, lint/dead-code clean, 27 Lucide icons bundled, signed APK and Linux build.

v0.10.0 was a big library and editor upgrade:

- **Notewise-inspired home:** search, folder cards, a responsive grid of real cached first-page
  note thumbnails, ••• action sheets, and a Settings sheet replacing the footer. Create, rename,
  recolour or delete folders, move notes between them, and rename or delete notebooks.
- **Cached thumbnails + page manager:** shared Blood code renders paper/PDF thumbnails and caches
  them under `~/.cache/bloodnotes/thumbs` on Linux or app-private storage on Android. Tap the
  page indicator for a Pages sheet to jump, rename or delete pages (including PDF pages with
  stable mapping); 100+ page indicators grow instead of truncating.
- **Full-resolution neighbours + polish:** while the PDF worker is idle, up to two adjacent pages
  are prefetched at up to 2048 px (LRU 2); hiding chrome on Android enters immersive fullscreen;
  the page scrubber fills the available height and fades after 2.5 s. 48 host tests pass.

v0.9.0 smoothed out the editor after the async PDF changes:

- **Stable async PDFs:** uploaded viewport textures are matched against the notebook, page and
  camera. A previous page's texture is never stretched across the stage, and a same-page texture
  from an older camera is only transformed under the fallback sheet until the crisp background
  render arrives.
- **Transient zoom pill and page scrubber:** the zoom pill moved above the bottom colour bar,
  appears only after real scroll/zoom activity and fades out after 1.2 s. Desktop zooms with
  Ctrl/Cmd + wheel or Ctrl/Cmd + `=` / `-` / `0`. Continuous layouts get a right-edge scrubber
  (top = first page, bottom = last) that settles the active page on release.
- **Finger mode and tap-to-hide chrome:** a hand/pencil icon in the toolbar switches one-finger
  scrolling and drawing/erasing, with a press-and-hold tooltip; two fingers still pan/zoom in
  draw mode. A single finger tap hides or shows all chrome, stylus taps still draw, and
  eraser-mode finger taps wait for movement. 43 host tests pass.

v0.8.0 brought three big improvements:

- **Native-feeling kinetic scrolling:** release velocity uses Android's default `VelocityTracker`
  LSQ2 estimator (100 ms horizon, 40 ms stop detection, 50–8000 dp/s) and motion follows
  `OverScroller`'s cubic deceleration spline with Android's `friction 0.015`, `INFLEXION 0.35`
  and edge-duration adjustment. Fast flicks travel the same distance/duration as Android's native
  scrolling.
- **Background PDF rendering:** PDFium viewport renders, full-page gesture sheets and continuous
  page thumbnails run on a dedicated worker thread (serialized by a global PDFium mutex); the UI
  thread only submits/polls/uploads textures, so kinetic scrolling no longer blocks on PDFium.
- **Paper pages in PDF notebooks:** **+** now appends ruled paper pages after the PDF pages
  instead of producing a broken pseudo-PDF page; added pages keep their template, ink and
  export as appended PDF pages.

v0.7.0 upgraded Bloodnotes to **Blood 0.0.30** and cleaned up the internals for long-term
growth without changing the `.bnote` format or UI behavior: state is grouped by domain, the
core is split into `edit/`, `ink/` and `ui/` modules, and a shared `hostkit/` runtime now owns
PDF viewport, thumbnail and export preparation for both Android and Linux. Legacy helpers and
dead code are gone, lint/dead-code checks are clean, exports include ink from lazy pages that
were never opened, and only the 17 icons actually used are bundled. 35 host tests pass.

v0.6.1 fixed the Android fling render loop (frame ticks now invalidate the scene before
presenting, so inertia animates smoothly while active and the render loop goes idle again when
the fling/preview work ends). Screenshots are served from the separate
[paperbenni-bot/assets](https://github.com/paperbenni-bot/assets) repo.

v0.6.0 added **pure-Blood kinetic fling (camera inertia)** shared by Android and Linux:

- **Flick to scroll:** releasing after a fast pan hands off to a timestamped velocity tracker
  in `core/edit/fling.blood` (weighted 100 ms secant estimate; holding still before lifting
  decays to zero). Fling integrates exact exponential decay per frame (`k=4.2/s`, speed
  clamped 110–6000 dp/s, stops below 18 dp/s), clamps at page/strip edges, cancels on any
  touch, pinch or navigation, and respects `reduce_motion`.
- **Every pan path:** single-finger drags, two-finger pans, zoomed single-page panning and
  continuous vertical/horizontal page scrolling. During a fling the cached PDF/tile transform
  and preview tiles keep frames fluid; when it settles the nearest page becomes active and the
  crisp render + frame-budgeted tile upgrade run.
- **No platform physics glue:** Android drives the same core integrator from its `EV_TICK`
  display link; Linux uses a self-perpetuating `Cmds.after(8 ms, FlingTick)` timer plus
  `TileTick` for post-pan preview upgrades. No `VelocityTracker`/`OverScroller` JNI shim.

v0.5.0 brought **continuous page layouts** and a **high-zoom panning performance pass**:

- **Continuous pages:** PDF notebooks open as a vertical stack by default; the page-pill layout
  button cycles Single / Vertical / Horizontal and persists per notebook. Scroll naturally
  between pages: the page nearest the viewport centre becomes active and gets the crisp PDF
  viewport + full-resolution ink tiles, while neighbouring pages show cached low-res PDF (800 px)
  and ink (512 px) previews with annotations visible. Touching any visible page draws on it
  directly; Prev/Next/Add scroll to the target page without resetting zoom; pinch-zoom stays
  centred on the viewport.
- **Panning speed:** pure pans bake missing tiles as 128 px previews immediately, then upgrade
  them to 256 px inside a 4 ms/frame CPU budget; a per-page spatial index finds only strokes
  overlapping a tile; blank tiles skip raster/upload; opaque pen cores overwrite without blending;
  Android prepares tiles once per rendered frame instead of once per pointer sample.
- **Measured here (Linux headless, lavapipe, cold):** dense PDF page with 10k strokes at 800%
  zoom, 40 pan increments: **0.69 s** with previews vs **1.54 s** baking full tiles every pan;
  35-step continuous scroll through a 3-page PDF **0.39 s**; 10k-stroke flood page 0.71 s; 88-tile
  400% tablet view 1.24 s.
- **Known limits:** preview tiles and non-active page previews are intentionally soft until the
  active page/catch-up completes; fling uses fixed exponential friction rather than per-device
  tuning.

v0.4.1 fixed the high-zoom ink issues and the long-pan PDF margin gap:

- **High-zoom flicker / missing cells / misplaced stroke fragments fixed.** On a 1600×2560
  physical viewport at 400% the screen shows 88 tiles; the old 64-tile LRU cap evicted tiles the
  current grid still referenced, freed their image slots and let later uploads reuse those ids.
  The cache is now sized `visible_grid + 8`, evicts only older-tick tiles, and skips grid work
  during active wet drawing.
- **Long pans inside one gesture never show blank PDF margins.** Every PDF page also gets a
  cached full-page low-resolution texture (max side 1024 px) drawn under the transformed
  viewport texture during gestures; exposed margins show the complete page immediately while
  the crisp viewport region stays on top, then the settle render refreshes at full resolution.
  Pure pans also refresh exposed ink tiles incrementally.
- **CI/agent coverage:** `--size WxH` lets headless checks render tablet-sized surfaces
  (`--size 800x1280 --exec "open 0; zoom 4"`), and CI smoke-tests that case, the 10k-stroke
  flood page and the pan-gesture sheet.

v0.4.0 was the **Notewise-class ink engine** release. It keeps the v0.3 foundation —
`.bnote` v2 ZIP archives, one “+” menu for handwritten notes and linked/embedded PDFs,
aspect-correct PDF pages, zoom to 3200%, gesture-time cached PDF transforms, updater and
versioned downloads — and replaces the stroke renderer:

- **Brush geometry:** one filled variable-width ribbon per stroke (centripetal Catmull-Rom,
  clamped knots, adaptive flatness tessellation, pressure radius, round caps, two-rail alpha
  fringe). The same tessellator feeds live GPU triangles and the dry-ink tile rasterizer.
- **Wet/dry split:** the active stroke is vector geometry on top; long strokes memoize their
  finalized head and re-tessellate only the short tail plus a temporary fading prediction.
- **Dry-ink tile cache:** committed strokes are baked into 256 px transparent page-anchored
  tiles at exact 1:1 physical pixels. Only visible tiles are built; new pen strokes composite
  incrementally into touched tiles, highlighters re-bake only touched tiles, undo/erase rebuild
  lazily, and frames draw a handful of images independent of vector count.
- **Input:** Android consumes all coalesced historical stylus samples with per-sample pressure;
  capture radius adapts to zoom with a distance-adaptive pressure filter.
- **Measured here (Linux headless, lavapipe, 411×860@2x, cold):** 10,000 strokes / 120,000
  points in **0.66 s** including start-up (0.29 s base), versus 3.04 s and a 125 ms GPU submit
  for the old vector-every-frame path.

Limits we are upfront about: highlighter blending is translucent source-over rather than true
multiply in-app (PDF export uses Multiply), tessellation is CPU-side into one GPU batch, the
full-resolution tile cache is per open page, non-active continuous pages use 800 px PDF / 512 px
ink previews, and during a pinch-zoom-out old ink tiles can briefly show un-cached margins until
settle. Next: velocity-aware prefetch, PDF text search, share sheet, lasso, text boxes,
notebook rename/delete — see the [guide](/guide).

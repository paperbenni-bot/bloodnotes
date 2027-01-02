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
| **Android APK (v0.17.0, arm64-v8a, Android 9+)** | [bloodnotes-0.17.0.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.17.0.apk) |
| **Linux single file (v0.17.0, x86_64)** | [bloodnotes-0.17.0-linux-x86_64](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.17.0-linux-x86_64) |
| **Linux bundle (v0.17.0, x86_64)** | [bloodnotes-0.17.0-linux-x86_64.tar.gz](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-0.17.0-linux-x86_64.tar.gz) |
| **All releases** | https://github.com/paperbenni-bot/bloodnotes/releases |
| **Continuous build of `main`** | https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous |

APK and Linux files carry the version in their names, so successive downloads no longer
overwrite or collide in your Downloads folder. The unversioned `bloodnotes.apk` /
`bloodnotes-linux-x86_64` names remain published as legacy aliases only so phones running
v0.2.1 can still find the next update.

Linux: the single `bloodnotes-0.17.0-linux-x86_64` download is self-contained (PDFium is
embedded and extracted to a per-user cache on launch); the `.tar.gz` contains the same
single binary. The in-app updater replaces that one executable, so no sibling `libpdfium.so`
is needed or moved around. CI also builds a versioned AppImage
(`bloodnotes-<version>-linux-x86_64.AppImage`): it embeds the real binary and
`libpdfium.so` directly in its AppImage filesystem, so it foregoes the self-extracting
launcher/cache wrapper, and the in-app updater replaces the original `.AppImage` file (not
the read-only mount) when an update is installed.

> **Unreleased after v0.17.0 — AppImage release, inline text editing on pkg/ui's real multiline editor, independent finger/stylus draw-scroll modes and a scrollable bottom toolbar.**
> - **AppImage CI release.** CI packages the real Linux binary + `libpdfium.so` into `bloodnotes-<version>-linux-x86_64.AppImage` with an `AppRun` and no self-extracting launcher/cache wrapper, smoke-tests it in isolation, and publishes it with continuous and tag releases. The in-app updater downloads `.AppImage` assets and replaces the original `APPIMAGE` file.
> - **Real pkg/ui multiline text editor.** Inline page text boxes now use pkg/ui's `View.editor`/`SharedDocument`: native 2D caret and selection painting, Shift/Ctrl/Word/line selection shortcuts, clipboard, undo/redo, IME preedit and Enter newlines replace the custom hidden 1×1 field/manual caret. Android's hidden EditText bridge gains a multiline mode and keeps UTF-16 selection snapshots in sync with the shared document.
> - **Shared measured text layout.** Host font measurements feed one wrapping/layout model used by the editor, selection bbox/hit-testing/transforms, page thumbnails/previews and PDF text export; hostless CLI export falls back to pkg/ui's deterministic headless metrics.
> - **Finger/stylus modes + scrollable bottom toolbar.** The single hand tool is replaced by separate **finger draws / finger scrolls** and **stylus draws / stylus scrolls** toggles. Fingers still scroll by default but can draw/erase with the active tool on phones without a stylus; the stylus toggle is shown only after a real stylus (or eraser tip) is detected on Android or Linux and independently controls whether the stylus draws or pans. On narrow screens the bottom toolbar clips and scrolls horizontally by drag or wheel, with clamped offsets, kinetic fling, live hover-tooltip anchors and accessible button hit targets. Press-and-hold tooltips work on both toggles (`G` toggles finger mode; `Shift+G` toggles stylus mode when detected).

> **Status: v0.17.0 — Linux X11/XWayland input bridge (tablet pressure, touchscreen pan/pinch, touchpad pinch and horizontal scroll), Linux tool shortcuts with hover shortcut tooltips, `--size`-friendly 1280×720 desktop windows, fixed text drag previews, scroll-view wheel fixes, and a Native Wayland settings toggle.**
> - **Linux X11/XWayland input.** Desktop sessions now default to X11/XWayland, so the window manager draws minimize/maximize/close decorations. A second XCB connection with XInput 2.4 supplies graphics-tablet pressure, eraser tip and barrel buttons without needing raw `/dev/input` permissions; raw touch events provide touchscreen two-finger pan/pinch (single-finger touch uses X11 pointer emulation), XI 2.4 pinch gestures drive trackpad zoom, horizontal scroll valuators drive two-finger horizontal panning, and raw evdev remains a fallback for native Wayland/older X servers. X11 ignores non-left button releases so releasing a stylus barrel button mid-stroke no longer ends the stroke.
> - **Native Wayland toggle with honest warning.** Settings has a new **WINDOW** section with a **Native Wayland window** switch (default off = X11/XWayland; grayed out on Android). It persists to `$XDG_CONFIG_HOME/bloodnotes/settings.conf`, shows a restart hint when changed, and warns that native Wayland touchscreens, pen tablets and touchpad pinch do not work yet (plus GNOME draws no window controls), linking upstream [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968).
> - **Linux shortcuts + hover tooltips.** `P`/`H`/`E`/`T`/`S`/`V`/`G` select pen/highlighter/eraser/text/shapes/select/hand, `L`/`O`/`R`/`Y` select line/ellipse/rectangle/triangle, `Q`/`W` lasso/box select, `Shift+E` toggles eraser mode, `Ctrl+F` opens search, `Ctrl+Z`/`Ctrl+Shift+Z` undo/redo, Delete/Backspace deletes the selection. Holding or hovering tool buttons shows the shortcut in the tooltip.
> - **Text drag preview + scroll views.** Dragged/scaled/rotated text previews stay inside the page transform box so they track the selection bounding box, and rotation previews add the selection angle. Wheel input now reaches the kinetic home/editor search result lists too (not just the page manager and standard scroll views), and Ctrl/Cmd+wheel or pinch zooms smoothly.
> - **Linux window defaults.** Interactive windows open at 1280×720 (16:9) unless `--size` is passed; headless renders keep the 411×860 default. Delete/Backspace removes selections in selection mode.
> - **Text-editing status.** Inline page text editing is still a custom hidden 1×1 field with app-drawn wrapping, caret and bbox instead of `pkg/ui`'s standard multiline field/editor; its caret/bbox metrics and standard field selection shortcuts are intentionally left for a future migration rather than more custom tuning.
> - **Quality.** 76 pure-Blood tests, lint/dead-code clean, 36 Lucide icons bundled, signed APK and Linux build.

> **v0.15.1 — self-contained Linux binary (PDFium embedded), plus v0.15.0's hand tool, compact 8-handle anchored scaling, inline text keyboard fix, anchored tooltips, full-resolution ink on visible pages and PDF rendering during kinetic scrolling.**
> - **Self-contained Linux binary.** `build/bloodnotes-linux` is now a small launcher with the real
>   executable and `libpdfium.so` appended. On launch it extracts both into a content-addressed
>   per-user cache directory, points `LD_LIBRARY_PATH` at that directory and execs the real
>   binary (exporting `BLOODNOTES_LAUNCHER` so the in-app updater replaces the outer launcher).
>   The downloaded file works alone from any directory and updates stay single-file.
> - **Inline text keyboard fix.** The hidden inline input node now stays focusable (tiny
>   non-zero-alpha transparent field) so the Android IME opens immediately when starting or
>   editing text on the page, matching the other text fields.
> - **Selection handles and scaling.** Resize handles are smaller (14 dp squares, 24 dp rotate
>   knob) and there are eight scaling handles (four corners + four side midpoints) plus the
>   rotate knob. Scaling anchors the opposite corner/edge instead of the centre; corner handles
>   scale freely by default with a diagonal snap to the original aspect ratio (within 12°),
>   side handles scale one axis, and an `Aspect` chip in the selection options pill locks aspect
>   ratio when wanted. Live preview transforms the cached mesh/text on the CPU.
> - **Hand tool.** The bottom toolbar replaces the old finger/pencil toggle with a hand tool
>   that pans/scrolls with stylus, finger or left mouse drag; tapping it again returns to the
>   previous drawing/selection tool (pen, eraser, select, text, ...), and selecting another
>   tool exits hand mode automatically.
> - **Anchored tooltips.** The hand-tool hold tooltip is positioned directly above (or below,
>   near the top edge) its button at the button's true x-position instead of the screen edge,
>   and may overlay pills/toolbars while held.
> - **Full-resolution ink on every visible page.** Ink tile caches are per visible page with
>   per-page content revisions; continuous layouts keep top/bottom visible pages crisp at the
>   current zoom/DPI after scrolling settles, and editors no longer discard other pages' tiles
>   on active-page edits.
> - **Cleaner ink settling.** Exactly one ink layer is drawn per page (never a full-page
>   preview underneath tiles), previews contain only ink (text is always the crisp UI layer),
>   and a zoom settle keeps the previous grid as a single scaled fallback while the replacement
>   full-resolution grid builds behind it and swaps atomically. This removes resolution
>   flashing and mixed-resolution ghosting during zoom settling.
> - **PDF during kinetic scrolling.** Full-page PDF renders at the current zoom DPI are
>   prefetched for the active and all visible pages while panning/flinging (active page first,
>   ahead of low-res neighbor thumbnails), upload under a shared one-texture-per-frame budget
>   and are displayed page-anchored as soon as ready even before the fling settles. The exact
>   crisp viewport texture still takes over after settling.
> - **Quality.** 73 pure-Blood tests, lint/dead-code clean, 35 Lucide icons bundled, signed
>   APK and Linux build.
>
> **v0.12.0 — virtualized, cached and kinetic page manager; line/ellipse/rectangle drawing tools; lasso and rectangle stroke selection.**
> - **Virtualized, cached page manager.** The Pages sheet now builds only the rows intersecting its
>   viewport and requests previews only for pages actually visible. It no longer inflates the
>   whole archive on open: each visible page is inflated individually from its compressed entry.
>   Rendered previews are persisted per page as `.bt` files (`page-<note>-<page>.bt`) under the
>   platform cache directory, keyed by notebook revision and carrying the page title; warm opens
>   load all visible cache hits in batches, and cache misses render at most one page per frame.
>   The in-memory preview set evicts offscreen images past 256 entries. Rename loads only the
>   target page; confirmed delete loads the full archive only when needed for page renumbering.
> - **Pure-Blood kinetic page-manager scrolling.** Page-manager scroll offset and fling live in
>   pure Blood using the same LSQ2 velocity estimation and SplineOverScroller decay as the
>   canvas. The Android host now reports drag release/cancel (`EV_SCROLL_END`), so touch flicks
>   coast with momentum and stop at the ends; desktop still uses the mouse wheel. No native
>   ScrollView/RecyclerView was added and no Android minimum-version bump was needed.
> - **Shape drawing tools.** New **Line**, **Ellipse** and **Rectangle** tools draw straight
>   lines and closed shapes from a drag preview, with the pen colour/size palettes and a compact
>   tool picker in the options pill. Shapes are committed as sampled pen strokes so undo/redo,
>   erasing, selection, thumbnails, `.bnote` persistence and vector PDF export all work through
>   the existing ink pipeline unchanged.
> - **Lasso and rectangle select tools.** Draw a freeform loop or a selection box around ink to
>   select strokes (including shapes/highlighters). Selected strokes get a translucent accent
>   tint and bounding box; drag inside the selection to move all selected strokes live (clamped
>   to the page), with one undo step; the options pill shows the count and a Delete button.
>   Tapping empty space, switching tools, navigating, undo/redo or Back clears the selection.
> - 56 pure-Blood tests, lint/dead-code clean, 32 Lucide icons bundled, signed APK and Linux
>   build.
>
> **v0.11.0 — nested folder library with cropped cover thumbnails, page-thumbnail manager, Android keyboard input, and combined two-finger pan+zoom.**
> - **Nested folders in one mixed grid.** Folders and notes share one grid at each level
>   (folders first, then notes). Create a folder while inside another to nest it; back walks up
>   a level, folder cards show note and subfolder counts, moving a note shows full folder paths
>   (“School / Physics”), and deleting a folder removes its descendants while moving their notes
>   to the parent folder. `library.json` persists each folder's `parent`.
> - **Consistent home cards.** Note thumbnails crop-to-fill a fixed-aspect preview with no
>   letterbox bars and no page squashing. Card text sits above the thumbnail; longer titles may
>   shrink the preview but never change the shared card height.
> - **Page manager grid.** The Pages sheet is a scrollable responsive grid (2–4 columns) of real
>   page thumbnails rendered from the open notebook's paper/PDF pages, with current-page border
>   and number badge, title chips, tap-to-jump, per-page rename/delete and an Add page footer.
>   Previews load active-page-first then outward and are released when the sheet closes. On
>   Android, overlays no longer request raw pointer capture, so touch scrolling works in the
>   page manager and dialogs.
> - **Android text fields open the real keyboard.** A hidden-EditText `ImeBridge` (same approach
>   as blood-set) streams full UTF-8 text and UTF-16 selection through wire event 202, with
>   show/resume/hide/select and caret sync for Blood's state-backed search and dialog fields
>   (New folder, Rename note/folder, Rename page, Search).
> - **Two-finger pan + zoom together.** A 5% pinch deadzone from the gesture-start span plus a
>   0.2% frame threshold filters span jitter, while centroid pan deltas are always emitted —
>   even during zoom — so two-finger scrolling moves without twitching the zoom and pinch-pan
>   scales and moves simultaneously.
> - **Website version fix.** Download links are baked from `AndroidManifest.xml` using a
>   Markdown-safe `BNVERSIONTOKEN` and the site build fails if any placeholder survives.
> - 51 pure-Blood tests, lint/dead-code clean, 27 Lucide icons bundled.
>
> **v0.10.0 — Notewise-inspired library with folders and real cached note thumbnails, page manager, idle hi-res PDF neighbours, fullscreen chrome hiding.**
> - **New library home.** A Notewise-style home with search, folder cards, a responsive grid of real
>   rendered first-page note thumbnails, and ••• action sheets for notes and folders. The footer
>   is replaced by a **Settings** sheet (Notes folder, update check, website, app version).
> - **Folders and note management.** Create folders (with colours), rename/delete them, move notes
>   between folders, and rename or delete notebooks. Folder metadata and membership live in
>   `library.json` beside the `.bnote` files, so they travel with the notes folder. The default
>   Android label is now **Notes folder** (no hardcoded “Syncthing folder”).
> - **Cached note thumbnails.** First-page thumbnails are rendered in shared Blood code (paper
>   template + vector ink; PDFium page + ink overlay) and cached as compact `.bt` files:
>   `~/.cache/bloodnotes/thumbs/` on Linux and app-private `thumbs/` on Android. Cache entries are
>   keyed by the notebook revision so edits refresh them automatically.
> - **Page manager.** Tap the page indicator to open a Pages sheet: jump to a page, rename any
>   page, delete pages (including PDF pages, with a persisted page→PDF-index mapping so remaining
>   pages and export stay aligned), or add a page. The page indicator now grows with the number
>   of digits instead of truncating with “…” on 100+ page notebooks.
> - **Idle full-resolution PDF neighbours.** When the active viewport has settled and the
>   background worker is idle, up to two adjacent/visible PDF pages are prefetched as full-page
>   textures (up to 2048 px on the long side, one job at a time, LRU bounded to two pages). These
>   replace the 800 px previews on neighbouring pages while scrolling; the cache is released when
>   leaving the editor or changing zoom/page identity.
> - **Editor polish.** Hiding the chrome on Android now enters immersive fullscreen, hiding the
>   status/navigation bars until chrome returns. The right-edge page scrubber fills the available
>   height and fades out 2.5 s after scroll/zoom activity like the zoom pill.
> - 48 pure-Blood tests, lint/dead-code clean, 27 Lucide icons bundled.
>
> **v0.9.0 — stable async PDFs, transient zoom pill, page scrubber, finger draw mode and tap-to-hide chrome.**
> - **No PDF flicker after zoom/scroll.** Uploaded PDF viewport textures are matched against the
>   exact notebook, page and camera (zoom, pan, viewport, DPR, layout). A previous page's texture
>   is never stretched across the stage; a same-page texture from an older camera is transformed
>   to the new geometry only while the crisp background render is pending, underneath the
>   low-res sheet / cached thumbnail / white fallback. Fresh renders replace it as soon as the
>   worker finishes.
> - **Transient zoom pill.** The top bar now holds only Back and the page pill; the zoom pill
>   moved above the bottom colour bar on the right. It appears only after an actual scroll or
>   zoom (drag, fling, pinch, page navigation or scrubber) and fades out 1.2 s after activity
>   stops. On desktop Ctrl/Cmd + wheel zooms, and Ctrl/Cmd + `=` / `-` / `0` zoom in, out or fit.
> - **Side page scrubber.** Continuous multi-page layouts show a draggable pill on the right
>   edge: top is the first page, bottom is the last. Dragging scrubs the strip; releasing settles
>   the active page and triggers crisp PDF and ink refresh.
> - **Finger mode icon + tooltip.** The bottom toolbar's hand/pencil icon switches one-finger
>   behaviour between scrolling (default) and drawing/erasing. Press and hold the icon for a
>   tooltip describing the current mode. In drawing mode two fingers still pan and zoom; the
>   host cancels the finger stroke before the gesture starts.
> - **Tap to hide chrome.** A single finger tap in the editor (within 300 ms and 8 dp slop) hides
>   or shows every overlay — bars, pills, banners, scrubber and zoom hint. In draw mode a finger
>   tap cancels the pending stroke and toggles chrome without leaving a dot; stylus taps still
>   draw (and eraser-wielding fingers wait for movement before erasing).
> - 43 pure-Blood tests, lint/dead-code clean, 19 Lucide icons bundled.
>
> **v0.8.0 — Android-accurate fling, background PDF rendering, paper pages in PDF notebooks.**
> - **Kinetic fling now matches Android's `OverScroller` feel.** Release velocity uses Android's
>   default `VelocityTracker` LSQ2 estimator (unweighted quadratic fit over a 100 ms horizon,
>   20-sample ring, 40 ms pointer-stop gap, 50 dp/s minimum, 8000 dp/s maximum) and motion follows
>   the `SplineOverScroller` cubic deceleration spline (`friction 0.015`, `INFLEXION 0.35`,
>   `DECELERATION_RATE = ln(0.78)/ln(0.9)`, density-independent `physicalCoeff = 51890.2` dp);
>   layout edges use Android's `SPLINE_TIME` `adjustDuration` clamping. Fast flicks now travel
>   the same distance/duration as native scrolling (e.g. 1000 dp/s ≈ 194 dp / 555 ms, 8000 dp/s
>   ≈ 7186 dp / 2.57 s) instead of the old steeper exponential decay.
> - **PDF rendering runs on a background worker thread.** The `bnpdf` C shim now owns a dedicated
>   POSIX render worker (with a global PDFium mutex and worker-owned document/page handles);
>   viewport renders, full-page low-res gesture sheets and continuous-layout PDF thumbnails are
>   submitted as jobs and uploaded when ready. The UI thread only submits/polls/uploads and never
>   blocks on PDFium rasterization during scroll/fling; Android and Linux request frames only
>   while PDF work is active. PDF export and folder scanning still call PDFium synchronously
>   through the same mutex (never concurrently with the worker).
> - **Paper pages in PDF notebooks.** Adding a page to a PDF notebook now appends a **ruled paper
>   page after the PDF pages** instead of creating a broken pseudo-PDF page (which showed the
>   previous PDF texture). PDF pages stay aligned to their PDF page indices; added pages render
>   ruled paper + ink, persist their template in the page archive entry, participate in
>   continuous layouts/ink previews, and are appended as real PDF pages (with their strokes) in
>   the annotated PDF export.
> - 38 pure-Blood tests (new Android fling distance/duration/LSQ2 tests and mixed PDF/paper page
>   persistence tests), lint/dead-code clean.
>
> **v0.7.0 — Blood 0.0.30 upgrade and codebase cleanup for long-term growth.**
> - **Blood 0.0.30:** toolchain pin, lockfile, CI pins and vendored Android UI headers were
>   refreshed; migration notes were handled (`zip.Options.validate_paths` is enabled explicitly).
>   The `.bnote` v2 format and UI behavior are unchanged. See [How it is built](#how-it-is-built)
>   below for the architecture map.
> - **Cleaner, smaller modules:** `State` is now split into domain structs (`view`, `input`,
>   `history`, `pdf`, `ink`, `host`, `update`); `core/` is organized into `edit/`, `ink/` and
>   `ui/` folders instead of two 800–1250-line files; legacy JSON helpers and dead code were
>   removed.
> - **Shared host runtime (`hostkit/`):** PDF viewport rendering, low-res gesture sheet,
>   continuous-page thumbnails and PDF export prep now live in one package used by both Android
>   and Linux hosts, leaving each platform shell responsible only for storage I/O and its event
>   loop. `bnpdf` consumes `bn.Page`/`bn.Stroke` directly instead of duplicate export structs.
> - **PDF export correctness:** exporting a multi-page PDF now inflates lazy pages first, so ink
>   on pages that were never opened is included in the annotated copy.
> - **Lint/dead-code clean:** `blood-lint.json` enables the lexicon lints (zero findings) and
>   `blood lint --dead` reports none. Only the 17 Lucide icons actually used are baked/uploaded,
>   and palette colours are compile-time constants. 35 pure-Blood host tests pass.
>
> **v0.6.1 — fix Android fling rendering loop.**
> - **Kinetic fling now visibly animates on Android:** frame ticks advanced the pure-Blood
>   inertia state directly after `route_with`, but the UI scene still looked idle, so
>   `Surface.frame_with` skipped drawing until the next touch (state advanced, screen froze, then
>   teleported on tap). Tick frames that step a fling or upgrade preview tiles now invalidate the
>   scene before presenting; the host requests the next frame only while the fling/preview
>   work is active, so the render loop is never kept busy permanently.
> - **Screenshots moved out of this repo:** images now live in
>   [paperbenni-bot/assets](https://github.com/paperbenni-bot/assets) under `bloodnotes/` and are
>   linked from the README and website; they are refreshed only for major visual releases, not
>   on every app release.
>
> **v0.6.0 — pure-Blood kinetic fling (camera inertia), no platform physics glue.**
> - **Flick to scroll:** lifting a finger after a fast pan now hands off to a pure-Blood inertia
>   integrator shared by Android and Linux. A short timestamped ring buffer of camera positions
>   estimates release velocity (weighted secant estimate over the last 100 ms, newest weighted
>   highest); holding still before lifting naturally decays the velocity to zero, slow drags and
>   `reduce_motion` never start a fling. Exact exponential decay (`k = 4.2/s`, 110–6000 dp/s
>   clamp, stops below 18 dp/s) is integrated per frame; hitting a page/strip edge zeroes that
>   axis. Any new touch, pinch, layout/page navigation or Back cancels inertia immediately.
> - **Works everywhere a pan works:** single-finger drags, two-finger pans, zoomed single-page
>   panning, and continuous vertical/horizontal page scrolling. A fling keeps the cached
>   PDF/tile gesture transform alive (preview tiles for newly exposed cells, cached PDF sheet),
>   then settles on the page nearest the viewport centre and hands off to the crisp render and
>   the frame-budgeted tile upgrade.
> - **No Android `VelocityTracker`/`OverScroller` shim needed:** velocity and decay live in
>   `core/edit/fling.blood` next to the camera, so desktop and Android share the exact same feel.
>   Android steps inertia from its existing `EV_TICK` display link; Linux uses a self-perpetuating
>   `Cmds.after(8 ms, FlingTick)` timer (and `TileTick` for post-pan preview upgrades). The host
>   mechanisms are tiny (`fling_host_ticks` flag + tick call).
> - Added 4 focused tests (34 total): flick start/decay/edge stop, hold/slow/reduce-motion
>   rejection, touch-cancel + two-finger hand-off, and continuous cross-page fling + timer vs
>   host-tick scheduling.
>
> **v0.5.0 — continuous PDF pages, high-zoom panning performance pass, preview tiles.**
> - **Continuous pages:** PDF notebooks now open as a **vertical stack of pages** by default
>   (scroll straight through the document instead of pressing arrows). The layout button in the
>   page pill cycles **Single page → Vertical → Horizontal (side by side)** and the choice is
>   saved per notebook (`layout` in `notebook.json`). The active page is whichever page is
>   nearest the viewport centre after scroll settles; the crisp PDF viewport + ink tiles always
>   follow it. Neighbouring PDF pages use cached 800 px previews and neighbouring ink uses cached
>   512 px previews (LRU-bounded), so you can read and scroll through pages with annotations
>   visible everywhere. Pressing a stylus/eraser on any visible page draws on that page directly
>   (`PressAt`); Prev/Next/Add scroll to the target page, keeping the current zoom; pinch zoom
>   stays anchored on the viewport centre; two-finger pan at fit zoom scrolls the strip instead
>   of flipping pages.
> - **High-zoom panning is much lighter:**
>   - Pure pan gestures now bake missing tiles as **128 px previews immediately**, then upgrade
>     them to 256 px within a **4 ms-per-frame CPU budget** (progressively over the next frames,
>     so no frame stalls while scrolling). Flash/preview content is replaced by crisp tiles
>     automatically; hosts keep scheduling ticks while upgrades are pending.
>   - A **spatial index per page** (48 pt cells, flat linked lists, persistent across zoom
>     changes, updated incrementally on new strokes) finds only strokes overlapping a tile
>     instead of walking every stroke/point per pan event.
>   - **Empty tiles are recognised and skipped** — no raster pass, no upload, no image slot.
>   - **Rasterizer fast paths:** fully opaque pen core triangles overwrite pixels directly (no
>     destination read/blend), constant-alpha triangles skip alpha interpolation.
>   - **Android prepares tiles once per rendered frame (`EV_TICK`)** instead of once per
>     historical stylus/finger sample, and skips grid bookkeeping during wet drawing; fast
>     flicks no longer do tile work multiple times per frame.
> - **Measured here (Linux headless, lavapipe, cold process including start-up):** dense
>   PDF page with 10,000 strokes at 800% zoom, 40 pan increments: **0.69 s** with preview
>   pipeline vs **1.54 s** when every pan bakes full tiles synchronously; 35-step continuous
>   scroll across a 3-page PDF **0.39 s**; cold 10,000-stroke paper page 0.71 s, 88-tile
>   1600×2560 @ 400% flood page 1.24 s.
> - 35 pure-Blood host tests (kinetic fling velocity/decay/cancel, continuous geometry/clamp/scroll,
>   PDF default layout, PressAt drawing on a non-active page, per-page revisions, plus previous
>   ink/archive tests).
>
> **v0.4.1 — high-zoom tile cache fix, full-page PDF gesture sheet, faster wet drawing.**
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

## What works in v0.17.0

- **Library, folders and thumbnails.** A Notewise-inspired home with search, one mixed grid of
  nested folders and notes, cover-cropped first-page thumbnails on fixed-height cards (text above,
  long titles shrink only the preview), ••• note/folder action sheets, rename/delete notes, and a
  Settings sheet for the Notes folder, updates, website and the Linux X11/XWayland ↔ native-Wayland window toggle (grayed out on Android). Folders create inside the current
  folder, navigate with tappable breadcrumbs or back to any ancestor, show subfolder counts,
  move with notes via full paths, and delete recursively (descendant notes move to the parent).
  Folders can be moved into/out of other folders from their action sheet (cycles rejected),
  and the compact responsive grid fits up to eight columns on large tablets.
  Template picker with Blank / Ruled / Grid / Dots, add pages, page navigation, and
  Single / Vertical / Horizontal page layouts (PDFs default to vertical continuous; layout choice
  persists per notebook).
- **Vector ink and drawing tools.** Pen and highlighter strokes store sampled points with
  pressure; the eraser has **Whole** (red preview of target strokes, removed on release) and
  **Partial** (splits/trims strokes around the eraser disc with live preview) modes in the
  options pill; 40-step undo/redo per page; zoom (50–3200%), pan (finger/mouse drag), fit reset.
  Settled highlighter strokes are rasterized as a max-coverage union per stroke so curves and
  overlaps stay one clean alpha layer. **Shapes:** Line, Ellipse, Rectangle and Triangle tools
  render a live drag preview and commit sampled pen strokes with pen colour/size. **Selection:** Lasso and
  Rectangle select tools tint selected strokes and text boxes with a bounding box, eight
  compact scale handles (corners + side midpoints) and a rotate knob. Scaling anchors the
  opposite corner/edge; corner handles scale freely with a 12° diagonal aspect snap, side
  handles scale one axis, and the `Aspect` chip locks the ratio. Drag inside to move, drag a
  handle to scale, drag the knob to rotate (strokes), all committed as one undo step and
  clamped to the page; use the icon-only Delete button (with hold tooltip) in the options pill
  to remove the selection. Strokes are filled variable-width ribbons with Catmull-Rom centrelines and adaptive
  tessellation. Committed ink is rasterized into tiles; the live stroke is drawn as GPU triangles.
  The zoom pill is transient: it appears above the bottom bar after scroll/zoom activity and
  fades out 1.2 s after the last pan, fling, pinch or navigation. Desktop zooms with Ctrl/Cmd +
  wheel or Ctrl/Cmd + `=` / `-` / `0`. The page pill number opens the page manager: a virtualized
  scrollable grid of real cached page thumbnails (tap to jump, rename, delete, add) with
  pure-Blood kinetic touch scrolling on Android; only visible pages are rendered/cached and
  persistent per-page cache files make warm opens instant, and previews render asynchronously
  on the background worker while the grid scrolls. 100+ page notebooks grow the indicator
  instead of truncating it. Two-finger pan and zoom work simultaneously, with pinch
  deadzone filtering so parallel two-finger scrolling never jitters the zoom. On Android, tapping
  Search or any dialog text field opens the system keyboard through the hidden-EditText IME
  bridge with selection and caret sync.
- **Text tool.** The **T** toolbar button places editable text boxes on any page: tap empty
  space to create, tap a box to edit it inline using pkg/ui's real multiline `View.editor` /
  `SharedDocument` (native 2D caret/selection, selection shortcuts, clipboard, undo/redo, IME
  preedit and Enter newlines), with colour/size in the options pill and Done/Delete beside
  them. Android's hidden-EditText bridge runs in multiline mode for page boxes and keeps the
  UTF-16 selection in sync. Text boxes are selectable, movable, scalable and deletable with
  the selection tools. One host-measured layout model wraps text for the editor, bbox/hit
  testing/transforms, thumbnails/page previews and annotated PDF export; text draws crisp with
  the real UI font at every zoom and exports as real selectable PDF text.
- **Search.** The home top bar searches the whole library and the editor search button (left
  side of the top bar, immediately right of Back) searches the open notebook. Matches cover notebook/page
  titles, typed text boxes, archived page text and PDF text extracted via PDFium; matching
  pages list a snippet and tapping one jumps to that page. Home and editor result lists share
  pure-Blood kinetic scrolling with the page manager, so touch drags/flings coast smoothly.
  Extraction is incremental on host ticks with per-notebook caches keyed by revision.
- **Touch modes, toolbar scrolling and chrome.** The bottom toolbar's **finger toggle** switches
  fingers between scrolling (default) and drawing/erasing with the active tool, so phones
  without a stylus can draw with a finger again. The **stylus toggle** appears only after a
  real stylus or eraser tip is detected and independently switches the stylus between drawing
  (default) and scrolling. When the toolbar contents no longer fit a narrow screen (including
  after the stylus toggle appears) the pill clips and scrolls horizontally by drag or wheel
  with clamped offsets and kinetic fling; hover/hold tooltips follow the scrolled buttons and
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
  (P/H/E/T/S/V/G, L/O/R/Y, Q/W, Shift+E), hover shortcut tooltips, Cmd/Ctrl+Z /
  Cmd/Ctrl+Shift+Z undo/redo, Esc back and Delete/Backspace selection delete.
- **Plain-file storage v2 and Syncthing.** One `.bnote` ZIP archive per notebook in the chosen
  folder: `notebook.json` metadata, one DEFLATE-compressed `pages/NNNNN.ink` per page (including
  optional page title), optional `embedded.pdf`, plus a shared `library.json` for folder
  definitions and notebook→folder assignments. Opening the library inflates metadata only;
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

Commands (`;` or newline separated): `demo <name>`, `home`, `templates`, `new <blank|ruled|grid|dots>`,
`open <index>`, `title <text>`, `page <n>`, `prev-page`, `next-page`, `add-page`,
`tool <pen|highlighter|eraser|line|ellipse|rect|triangle|lasso|select-rect>`, `shape x0,y0,x1,y1`, `triangle x0,y0,x1,y1`, `eraser-mode <whole|partial>`,
`select-rect x0,y0,x1,y1`, `select-lasso x0,y0,...`, `delete-selection`, `color <i>`, `size <0|1|2>`, `zoom <f>`, `pan <x> <y>`,
`layout <single|vertical|horizontal>`, `gesture-pan <dx> <dy>`, `gesture-end`, `undo`, `redo`,
`stroke x,y,p x,y,p ...` (normalized page coordinates + pressure), `erase <x,y>`.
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

- **Next** — velocity-aware tile prefetch; share sheet on Android; PDF outlines/bookmarks;
  richer text fonts; moving ink tile rasterization off the UI thread; Linux touch/two-finger
  input when `pkg/ui`'s Linux shell supports it.
- **Later** — true multiply-blended wet highlighter rendering; images; handwriting OCR; tape;
  audio; optional infinite canvas; hand-drawn scribble-to-fill shapes.

## How it is built

```
core/                 bncore — pure Blood model, state, ink, UI, demos, agent, tests
  model.blood         Page/Stroke/Notebook/Doc, folders, library.json model, templates, palettes
  archive.blood       v2 .bnote ZIP, lazy page inflate helpers, PDF import archive helper
  state.blood         domain state structs (view/input/history/pdf/ink/host/update) + helpers
  layout.blood        fit/zoom/pan geometry, continuous layout scroll, side-scrubber mapping, limits
  thumbs.blood        shared note/page thumbnail geometry, RGBA cache encoding, paper+ink rasterizer
  page_mgr.blood      page-manager grid metrics, visible-page virtualization, kinetic scroll
  updater.blood       release tag parsing/comparison
  edit/
    update.blood      Msg dispatcher: tools, ink capture/erase, undo/redo, pages, layout
    shapes.blood      line/ellipse/rectangle/triangle parametric pen-stroke generation
    selection.blood   lasso/rect hit-testing, selection bbox/clear helpers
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
    editor.blood      page stage, tile grid / vector fallback, PDF layers, live wet ink, input
    home.blood        library, empty state, folder gate, "+" menu
    templates.blood   template geometry and template picker
    widgets.blood     buttons, pills, banners, positioned page boxes
    theme.blood       compile-time palette constants and colour helpers
    icons.blood, icon_masks.blood   Lucide masks baked at build time by tools/icons
  agent.blood         text command language over the same state
  demo.blood          seeded sample notes, stress/flood/live states
  core_tests.blood    74 host tests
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
blood test                                   # 74 tests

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

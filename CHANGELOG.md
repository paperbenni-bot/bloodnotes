# Changelog

Release notes and the version-by-version history of Bloodnotes. See the [releases page](https://github.com/paperbenni-bot/bloodnotes/releases) for downloadable builds.

## v0.22.0 — new notebook/page paper builder, page sizes, music template, heterogeneous documents and maintainability pass

- **Shared new-document / new-page paper builder.** Template tiles now show only a clean preview and name (no colour dots or descriptions), the Dots preview thumbnail is fixed, and the same builder drives the new-notebook screen, the Add page dialog and the per-page style dialog. The new-notebook flow asks for a document name.
- **Template density and sheet-music template.** Ruled, grid, dots and music templates expose Sparse / Normal / Dense spacing stored per document and per page; a five-line Music template was added. New pages default to the current page's template, density and size.
- **Page sizes and orientation.** Choose A4, A5, A6, Letter, Legal or B5 and portrait/landscape for new documents and pages. Each page keeps its own logical dimensions (with legacy fallback to notebook dimensions), and heterogeneous documents are laid out page-by-page with aspect-preserving fit in single, vertical and horizontal layouts.
- **Retroactive per-page styling.** The Pages sheet adds a style button for paper pages: change a single page's template, density, size or orientation, scaling ink/text on resize, as one undoable edit.
- **Heterogeneous PDFs and thumbnails.** PDF imports store every PDF page's real point size so mixed-size/mixed-orientation PDFs no longer render squashed; page manager thumbnails contain-fit each page, and exported PDFs use each page's real dimensions. Home cards no longer show a template label (page counts only).
- **Maintainability pass.** Shared paper-pattern geometry now drives both canvas previews/editor and CPU thumbnails; added typed `Rect`, `PageDim`, `InkBBox` and `PageGeom` helpers plus `TextLayout` metric methods, unified dialog primitives and UI key paths, deduplicated host session resets (also clears stale lazy-style requests/search hits), and split oversized editor/update/tests files by domain.
- **Quality.** 108 pure-Blood tests, lint/dead-code clean, 42 Lucide icons bundled.

## v0.21.0 — document top-bar redesign, page-jump pill, add-page menu, document menu and pie/gesture polish

- **Document top bar overhaul.** The editor top bar now has Back, Search, a four-square Pages (page manager) button and a three-dot document context menu; the old centered page pill and top-level export button are gone. The document menu contains Export annotated PDF, Rename document, Move to another folder and Delete document.
- **Page number in the zoom pill + numeric jump.** The transient page/zoom pill shows the current page number beside the zoom controls whenever scrolling/zooming/page activity makes it relevant. Tapping the page number opens a Go to page dialog with a numeric keyboard on Android and digit-only input, jumping to (and clamping within) the document.
- **Page manager add-page menu.** Add Page now opens a menu choosing placement (end, beginning, before current page) and page kind (duplicate current page, ruled page or completely blank page); duplicate copies the current page's paper, ink and text. Lazy pages are loaded before insertion and the operation retries automatically. The layout cycle button moved into the Pages header.
- **Pie menu UX and selection improvements.** Pie triggers open immediately on press and decide retrospectively: quick release leaves the menu open for click-to-choose, while sliding off/holding switches to drag-direction mode. The selection pie trigger moved above the middle of the selection and the rotate knob swapped to the top-right corner. Single-entry pies center their entry; the canvas context menu adds Paste (with real stroke/text clipboard paste, single undo) on long-press; single finger tap toggles UI after a double-tap window and double tap toggles 2x zoom at the tap point.
- **Hidden chrome stability and Android cutout.** Hiding the UI no longer shifts width-limited content when the effective scale is unchanged, and hidden full-screen content extends behind system bars/notch; Android windows use short-edges cutout layout and a matching window background to remove the black notch bar.
- **Quality.** 99 pure-Blood tests, lint/dead-code clean, 41 Lucide icons bundled, signed APK and Linux build.

## v0.20.0 — reusable pie menus, selection copy/duplicate/cut and hold-mode direction cone

- **Reusable pie menus.** Blender-style radial menus support up to 8 entries: icon-only entries are circles, labeled entries are single capsule pills with an icon circle on the left and text on the right, and a small hub circle marks the center. Hold a trigger to drag toward an entry and release, or tap it to open a persistent menu that requires clicking an entry (hovering and releasing never triggers). Entries animate outward from the center with a non-overlapping auto-radius layout, labels fade in once there is room, and the whole menu shifts inside the screen/stage near edges. Menus with more than 8 entries keep the first 3 entries as upper pie bubbles (top, up-right, up-left) and place the rest in a context-menu list below.
- **Selection context menu.** A three-dot trigger sits beside an active selection; tapping opens tap mode and holding opens hold mode. Hold mode highlights the chosen direction and draws a soft directional cone gradient from the pie center toward the finger. The menu contains Copy, Duplicate and Cut, closes on Back/Escape, tool changes, selection clearing, undo/redo, search, page manager and text editing, and is backed by a reusable item catalog/state machine for future pie menus.
- **Selection actions.** Copy stores selected strokes and text boxes in an in-memory object clipboard. Duplicate offsets the selection copies and selects them; Cut copies then removes the selection. Duplicate and Cut are single undo/redo steps that update page revisions, dirty/save state and ink caches like other edits.
- **Icons and tests.** Added Lucide copy, duplicate and scissors masks (39 bundled icons). Added tests for pie layout, edge clamping, overflow list geometry, tap vs. hold activation, stale hold timers, icon/label pill geometry, and copy/duplicate/cut undo behavior.
- **Quality.** 92 pure-Blood tests, lint/dead-code clean, 39 Lucide icons bundled, signed APK and Linux build.

## v0.19.0 — cross-page selection drag, text tool width handle, text selection rotation, safe text scaling and tap-outside dismissal

- **Cross-page selection drag.** In continuous vertical and horizontal layouts, dragging a selection past a page edge keeps it at the source edge until the entire selection fits on the adjacent page (skipping unloaded lazy pages), then previews and follows the pointer on that page. Release transfers the selected strokes and text boxes to the destination page in its coordinates, preserves existing destination content, keeps the moved objects selected, and records one two-page undo step that returns to the source page on undo and to the destination on redo. Single-page layouts still clamp to the current page.
- **Text width handle.** The active text box shows a draggable width handle on its right edge (rotated boxes drag along their local reading direction). Width updates live while the box height follows the wrapped draft and the font size stays fixed; Done commits width+height with the rest of the draft as one undo step and Cancel restores the starting width.
- **Text boxes rotate in selections.** The rotate knob now appears and works for text-only and mixed ink+text selections, previewing and committing rotation with the same undo step; rotated text boxes hit-test, reopen and export to PDF along their rotated bounds. On Linux, where pkg/ui's shell ignores `Style.rotation`, rotated boxes and live previews render through a cached FreeType/HarfBuzz RGBA texture fallback, and editing a rotated box opens it upright before restoring its angle on commit. Tests cover preview transforms, rotated hit-testing, mixed selection undo and Linux upright editing.
- **Scaling text down never grows the font.** Corner scaling now derives font size from the geometric mean of both axis factors, so narrowing a selected text box cannot wrap into a taller block or enlarge the font; horizontal side handles change wrap width only and vertical side handles scale font size.
- **Tap outside dismisses text editing first.** With the text tool active, tapping outside the active editing box commits and closes it (dismissing the Android keyboard) without creating another box; a second tap creates the next box. Continuous-layout taps on another visible page behave the same.
- **Quality.** 88 pure-Blood tests, lint/dead-code clean, 36 Lucide icons bundled, signed APK and Linux build.

## v0.18.0 — AppImage release, pkg/ui multiline text editor, independent finger/stylus modes, scrollable bottom pills, editable color palettes, shape fills and selection recoloring

Editable color palettes with an HSV picker, shape stroke+fill colors, selection recolor/refill, horizontally scrollable bottom pills, independent finger/stylus draw-scroll modes, pkg/ui's real multiline text editor, and the CI AppImage release.

- **AppImage CI release.** CI packages the real Linux binary + `libpdfium.so` into `bloodnotes-<version>-linux-x86_64.AppImage` with an `AppRun` and no self-extracting launcher/cache wrapper, smoke-tests it in isolation, and publishes it with continuous and tag releases. The in-app updater downloads `.AppImage` assets and replaces the original `APPIMAGE` file.
- **Real pkg/ui multiline text editor.** Inline page text boxes now use pkg/ui's `View.editor`/`SharedDocument`: native 2D caret and selection painting, Shift/Ctrl/Word/line selection shortcuts, clipboard, undo/redo, IME preedit and Enter newlines replace the custom hidden 1×1 field/manual caret. Android's hidden EditText bridge gains a multiline mode and keeps UTF-16 selection snapshots in sync with the shared document.
- **Shared measured text layout.** Host font measurements feed one wrapping/layout model used by the editor, selection bbox/hit-testing/transforms, page thumbnails/previews and PDF text export; hostless CLI export falls back to pkg/ui's deterministic headless metrics.
- **Finger/stylus modes + scrollable bottom toolbar.** The single hand tool is replaced by separate **finger draws / finger scrolls** and **stylus draws / stylus scrolls** toggles. Fingers still scroll by default but can draw/erase with the active tool on phones without a stylus; the stylus toggle is shown only after a real stylus (or eraser tip) is detected on Android or Linux and independently controls whether the stylus draws or pans. On narrow screens the bottom toolbar clips and scrolls horizontally by drag or wheel, with clamped offsets, kinetic fling, live hover-tooltip anchors and accessible button hit targets. Press-and-hold tooltips work on both toggles (`G` toggles finger mode; `Shift+G` toggles stylus mode when detected).
- **Editable color palettes, shape fills and selection recoloring.** The toolbar color dots are now user-editable palettes (stroke, highlighter and fill, with sensible defaults) persisted in `library.json`. Tapping an unselected swatch selects it; tapping the already-selected swatch again opens an HSV color picker (saturation/value square, hue bar, live old/new preview and hex readout) that replaces that palette slot. Shape tools show two palettes — an outline-only stroke palette and a filled fill palette with an explicit No fill swatch — and Ellipse, Rectangle and Triangle commit closed shapes with both stroke and fill (rendered on canvas/tiles/thumbnails and exported as PDF fill paths). With the selection tool active, selected ink/text shows the stroke palette for undoable recoloring and selected shapes also show the fill palette for undoable refill/no-fill edits; tapping the currently applied swatch opens the picker and applies the replacement to the selection too. The options pill now scrolls horizontally with drag and wheel, matching the main toolbar on narrow screens.

- **Quality.** 79 pure-Blood tests, lint/dead-code clean, 36 Lucide icons bundled, signed APK and Linux build.

## v0.17.0 — Linux X11/XWayland input bridge (tablet pressure, touchscreen pan/pinch, touchpad pinch and horizontal scroll), Linux tool shortcuts with hover shortcut tooltips, `--size`-friendly 1280×720 desktop windows, fixed text drag previews, scroll-view wheel fixes, and a Native Wayland settings toggle.

- **Linux X11/XWayland input.** Desktop sessions now default to X11/XWayland, so the window manager draws minimize/maximize/close decorations. A second XCB connection with XInput 2.4 supplies graphics-tablet pressure, eraser tip and barrel buttons without needing raw `/dev/input` permissions; raw touch events provide touchscreen two-finger pan/pinch (single-finger touch uses X11 pointer emulation), XI 2.4 pinch gestures drive trackpad zoom, horizontal scroll valuators drive two-finger horizontal panning, and raw evdev remains a fallback for native Wayland/older X servers. X11 ignores non-left button releases so releasing a stylus barrel button mid-stroke no longer ends the stroke.
- **Native Wayland toggle with honest warning.** Settings has a new **WINDOW** section with a **Native Wayland window** switch (default off = X11/XWayland; grayed out on Android). It persists to `$XDG_CONFIG_HOME/bloodnotes/settings.conf`, shows a restart hint when changed, and warns that native Wayland touchscreens, pen tablets and touchpad pinch do not work yet (plus GNOME draws no window controls), linking upstream [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968).
- **Linux shortcuts + hover tooltips.** `P`/`H`/`E`/`T`/`S`/`V`/`G` select pen/highlighter/eraser/text/shapes/select/hand, `L`/`O`/`R`/`Y` select line/ellipse/rectangle/triangle, `Q`/`W` lasso/box select, `Shift+E` toggles eraser mode, `Ctrl+F` opens search, `Ctrl+Z`/`Ctrl+Shift+Z` undo/redo, Delete/Backspace deletes the selection. Holding or hovering tool buttons shows the shortcut in the tooltip.
- **Text drag preview + scroll views.** Dragged/scaled/rotated text previews stay inside the page transform box so they track the selection bounding box, and rotation previews add the selection angle. Wheel input now reaches the kinetic home/editor search result lists too (not just the page manager and standard scroll views), and Ctrl/Cmd+wheel or pinch zooms smoothly.
- **Linux window defaults.** Interactive windows open at 1280×720 (16:9) unless `--size` is passed; headless renders keep the 411×860 default. Delete/Backspace removes selections in selection mode.
- **Text-editing status.** Inline page text editing is still a custom hidden 1×1 field with app-drawn wrapping, caret and bbox instead of `pkg/ui`'s standard multiline field/editor; its caret/bbox metrics and standard field selection shortcuts are intentionally left for a future migration rather than more custom tuning.
- **Quality.** 74 pure-Blood tests, lint/dead-code clean, 35 Lucide icons bundled, signed APK and Linux build.

## v0.15.1 — self-contained Linux binary (PDFium embedded), plus v0.15.0's hand tool, compact 8-handle anchored scaling, inline text keyboard fix, anchored tooltips, full-resolution ink on visible pages and PDF rendering during kinetic scrolling.

- **Self-contained Linux binary.** `build/bloodnotes-linux` is now a small launcher with the real
  executable and `libpdfium.so` appended. On launch it extracts both into a content-addressed
  per-user cache directory, points `LD_LIBRARY_PATH` at that directory and execs the real
  binary (exporting `BLOODNOTES_LAUNCHER` so the in-app updater replaces the outer launcher).
  The downloaded file works alone from any directory and updates stay single-file.
- **Inline text keyboard fix.** The hidden inline input node now stays focusable (tiny
  non-zero-alpha transparent field) so the Android IME opens immediately when starting or
  editing text on the page, matching the other text fields.
- **Selection handles and scaling.** Resize handles are smaller (14 dp squares, 24 dp rotate
  knob) and there are eight scaling handles (four corners + four side midpoints) plus the
  rotate knob. Scaling anchors the opposite corner/edge instead of the centre; corner handles
  scale freely by default with a diagonal snap to the original aspect ratio (within 12°),
  side handles scale one axis, and an `Aspect` chip in the selection options pill locks aspect
  ratio when wanted. Live preview transforms the cached mesh/text on the CPU.
- **Hand tool.** The bottom toolbar replaces the old finger/pencil toggle with a hand tool
  that pans/scrolls with stylus, finger or left mouse drag; tapping it again returns to the
  previous drawing/selection tool (pen, eraser, select, text, ...), and selecting another
  tool exits hand mode automatically.
- **Anchored tooltips.** The hand-tool hold tooltip is positioned directly above (or below,
  near the top edge) its button at the button's true x-position instead of the screen edge,
  and may overlay pills/toolbars while held.
- **Full-resolution ink on every visible page.** Ink tile caches are per visible page with
  per-page content revisions; continuous layouts keep top/bottom visible pages crisp at the
  current zoom/DPI after scrolling settles, and editors no longer discard other pages' tiles
  on active-page edits.
- **Cleaner ink settling.** Exactly one ink layer is drawn per page (never a full-page
  preview underneath tiles), previews contain only ink (text is always the crisp UI layer),
  and a zoom settle keeps the previous grid as a single scaled fallback while the replacement
  full-resolution grid builds behind it and swaps atomically. This removes resolution
  flashing and mixed-resolution ghosting during zoom settling.
- **PDF during kinetic scrolling.** Full-page PDF renders at the current zoom DPI are
  prefetched for the active and all visible pages while panning/flinging (active page first,
  ahead of low-res neighbor thumbnails), upload under a shared one-texture-per-frame budget
  and are displayed page-anchored as soon as ready even before the fling settles. The exact
  crisp viewport texture still takes over after settling.
- **Quality.** 73 pure-Blood tests, lint/dead-code clean, 35 Lucide icons bundled, signed
  APK and Linux build.

## v0.12.0 — virtualized, cached and kinetic page manager; line/ellipse/rectangle drawing tools; lasso and rectangle stroke selection.

- **Virtualized, cached page manager.** The Pages sheet now builds only the rows intersecting its
  viewport and requests previews only for pages actually visible. It no longer inflates the
  whole archive on open: each visible page is inflated individually from its compressed entry.
  Rendered previews are persisted per page as `.bt` files (`page-<note>-<page>.bt`) under the
  platform cache directory, keyed by notebook revision and carrying the page title; warm opens
  load all visible cache hits in batches, and cache misses render at most one page per frame.
  The in-memory preview set evicts offscreen images past 256 entries. Rename loads only the
  target page; confirmed delete loads the full archive only when needed for page renumbering.
- **Pure-Blood kinetic page-manager scrolling.** Page-manager scroll offset and fling live in
  pure Blood using the same LSQ2 velocity estimation and SplineOverScroller decay as the
  canvas. The Android host now reports drag release/cancel (`EV_SCROLL_END`), so touch flicks
  coast with momentum and stop at the ends; desktop still uses the mouse wheel. No native
  ScrollView/RecyclerView was added and no Android minimum-version bump was needed.
- **Shape drawing tools.** New **Line**, **Ellipse** and **Rectangle** tools draw straight
  lines and closed shapes from a drag preview, with the pen colour/size palettes and a compact
  tool picker in the options pill. Shapes are committed as sampled pen strokes so undo/redo,
  erasing, selection, thumbnails, `.bnote` persistence and vector PDF export all work through
  the existing ink pipeline unchanged.
- **Lasso and rectangle select tools.** Draw a freeform loop or a selection box around ink to
  select strokes (including shapes/highlighters). Selected strokes get a translucent accent
  tint and bounding box; drag inside the selection to move all selected strokes live (clamped
  to the page), with one undo step; the options pill shows the count and a Delete button.
  Tapping empty space, switching tools, navigating, undo/redo or Back clears the selection.
- 56 pure-Blood tests, lint/dead-code clean, 32 Lucide icons bundled, signed APK and Linux
  build.

## v0.11.0 — nested folder library with cropped cover thumbnails, page-thumbnail manager, Android keyboard input, and combined two-finger pan+zoom.

- **Nested folders in one mixed grid.** Folders and notes share one grid at each level
  (folders first, then notes). Create a folder while inside another to nest it; back walks up
  a level, folder cards show note and subfolder counts, moving a note shows full folder paths
  (“School / Physics”), and deleting a folder removes its descendants while moving their notes
  to the parent folder. `library.json` persists each folder's `parent`.
- **Consistent home cards.** Note thumbnails crop-to-fill a fixed-aspect preview with no
  letterbox bars and no page squashing. Card text sits above the thumbnail; longer titles may
  shrink the preview but never change the shared card height.
- **Page manager grid.** The Pages sheet is a scrollable responsive grid (2–4 columns) of real
  page thumbnails rendered from the open notebook's paper/PDF pages, with current-page border
  and number badge, title chips, tap-to-jump, per-page rename/delete and an Add page footer.
  Previews load active-page-first then outward and are released when the sheet closes. On
  Android, overlays no longer request raw pointer capture, so touch scrolling works in the
  page manager and dialogs.
- **Android text fields open the real keyboard.** A hidden-EditText `ImeBridge` (same approach
  as blood-set) streams full UTF-8 text and UTF-16 selection through wire event 202, with
  show/resume/hide/select and caret sync for Blood's state-backed search and dialog fields
  (New folder, Rename note/folder, Rename page, Search).
- **Two-finger pan + zoom together.** A 5% pinch deadzone from the gesture-start span plus a
  0.2% frame threshold filters span jitter, while centroid pan deltas are always emitted —
  even during zoom — so two-finger scrolling moves without twitching the zoom and pinch-pan
  scales and moves simultaneously.
- **Website version fix.** Download links are baked from `AndroidManifest.xml` using a
  Markdown-safe `BNVERSIONTOKEN` and the site build fails if any placeholder survives.
- 51 pure-Blood tests, lint/dead-code clean, 27 Lucide icons bundled.

## v0.10.0 — Notewise-inspired library with folders and real cached note thumbnails, page manager, idle hi-res PDF neighbours, fullscreen chrome hiding.

- **New library home.** A Notewise-style home with search, folder cards, a responsive grid of real
  rendered first-page note thumbnails, and ••• action sheets for notes and folders. The footer
  is replaced by a **Settings** sheet (Notes folder, update check, website, app version).
- **Folders and note management.** Create folders (with colours), rename/delete them, move notes
  between folders, and rename or delete notebooks. Folder metadata and membership live in
  `library.json` beside the `.bnote` files, so they travel with the notes folder. The default
  Android label is now **Notes folder** (no hardcoded “Syncthing folder”).
- **Cached note thumbnails.** First-page thumbnails are rendered in shared Blood code (paper
  template + vector ink; PDFium page + ink overlay) and cached as compact `.bt` files:
  `~/.cache/bloodnotes/thumbs/` on Linux and app-private `thumbs/` on Android. Cache entries are
  keyed by the notebook revision so edits refresh them automatically.
- **Page manager.** Tap the page indicator to open a Pages sheet: jump to a page, rename any
  page, delete pages (including PDF pages, with a persisted page→PDF-index mapping so remaining
  pages and export stay aligned), or add a page. The page indicator now grows with the number
  of digits instead of truncating with “…” on 100+ page notebooks.
- **Idle full-resolution PDF neighbours.** When the active viewport has settled and the
  background worker is idle, up to two adjacent/visible PDF pages are prefetched as full-page
  textures (up to 2048 px on the long side, one job at a time, LRU bounded to two pages). These
  replace the 800 px previews on neighbouring pages while scrolling; the cache is released when
  leaving the editor or changing zoom/page identity.
- **Editor polish.** Hiding the chrome on Android now enters immersive fullscreen, hiding the
  status/navigation bars until chrome returns. The right-edge page scrubber fills the available
  height and fades out 2.5 s after scroll/zoom activity like the zoom pill.
- 48 pure-Blood tests, lint/dead-code clean, 27 Lucide icons bundled.

## v0.9.0 — stable async PDFs, transient zoom pill, page scrubber, finger draw mode and tap-to-hide chrome.

- **No PDF flicker after zoom/scroll.** Uploaded PDF viewport textures are matched against the
  exact notebook, page and camera (zoom, pan, viewport, DPR, layout). A previous page's texture
  is never stretched across the stage; a same-page texture from an older camera is transformed
  to the new geometry only while the crisp background render is pending, underneath the
  low-res sheet / cached thumbnail / white fallback. Fresh renders replace it as soon as the
  worker finishes.
- **Transient zoom pill.** The top bar now holds only Back and the page pill; the zoom pill
  moved above the bottom colour bar on the right. It appears only after an actual scroll or
  zoom (drag, fling, pinch, page navigation or scrubber) and fades out 1.2 s after activity
  stops. On desktop Ctrl/Cmd + wheel zooms, and Ctrl/Cmd + `=` / `-` / `0` zoom in, out or fit.
- **Side page scrubber.** Continuous multi-page layouts show a draggable pill on the right
  edge: top is the first page, bottom is the last. Dragging scrubs the strip; releasing settles
  the active page and triggers crisp PDF and ink refresh.
- **Finger mode icon + tooltip.** The bottom toolbar's hand/pencil icon switches one-finger
  behaviour between scrolling (default) and drawing/erasing. Press and hold the icon for a
  tooltip describing the current mode. In drawing mode two fingers still pan and zoom; the
  host cancels the finger stroke before the gesture starts.
- **Tap to hide chrome.** A single finger tap in the editor (within 300 ms and 8 dp slop) hides
  or shows every overlay — bars, pills, banners, scrubber and zoom hint. In draw mode a finger
  tap cancels the pending stroke and toggles chrome without leaving a dot; stylus taps still
  draw (and eraser-wielding fingers wait for movement before erasing).
- 43 pure-Blood tests, lint/dead-code clean, 19 Lucide icons bundled.

## v0.8.0 — Android-accurate fling, background PDF rendering, paper pages in PDF notebooks.

- **Kinetic fling now matches Android's `OverScroller` feel.** Release velocity uses Android's
  default `VelocityTracker` LSQ2 estimator (unweighted quadratic fit over a 100 ms horizon,
  20-sample ring, 40 ms pointer-stop gap, 50 dp/s minimum, 8000 dp/s maximum) and motion follows
  the `SplineOverScroller` cubic deceleration spline (`friction 0.015`, `INFLEXION 0.35`,
  `DECELERATION_RATE = ln(0.78)/ln(0.9)`, density-independent `physicalCoeff = 51890.2` dp);
  layout edges use Android's `SPLINE_TIME` `adjustDuration` clamping. Fast flicks now travel
  the same distance/duration as native scrolling (e.g. 1000 dp/s ≈ 194 dp / 555 ms, 8000 dp/s
  ≈ 7186 dp / 2.57 s) instead of the old steeper exponential decay.
- **PDF rendering runs on a background worker thread.** The `bnpdf` C shim now owns a dedicated
  POSIX render worker (with a global PDFium mutex and worker-owned document/page handles);
  viewport renders, full-page low-res gesture sheets and continuous-layout PDF thumbnails are
  submitted as jobs and uploaded when ready. The UI thread only submits/polls/uploads and never
  blocks on PDFium rasterization during scroll/fling; Android and Linux request frames only
  while PDF work is active. PDF export and folder scanning still call PDFium synchronously
  through the same mutex (never concurrently with the worker).
- **Paper pages in PDF notebooks.** Adding a page to a PDF notebook now appends a **ruled paper
  page after the PDF pages** instead of creating a broken pseudo-PDF page (which showed the
  previous PDF texture). PDF pages stay aligned to their PDF page indices; added pages render
  ruled paper + ink, persist their template in the page archive entry, participate in
  continuous layouts/ink previews, and are appended as real PDF pages (with their strokes) in
  the annotated PDF export.
- 38 pure-Blood tests (new Android fling distance/duration/LSQ2 tests and mixed PDF/paper page
  persistence tests), lint/dead-code clean.

## v0.7.0 — Blood 0.0.30 upgrade and codebase cleanup for long-term growth.

- **Blood 0.0.30:** toolchain pin, lockfile, CI pins and vendored Android UI headers were
  refreshed; migration notes were handled (`zip.Options.validate_paths` is enabled explicitly).
  The `.bnote` v2 format and UI behavior are unchanged. See [How it is built](README.md#how-it-is-built)
  below for the architecture map.
- **Cleaner, smaller modules:** `State` is now split into domain structs (`view`, `input`,
  `history`, `pdf`, `ink`, `host`, `update`); `core/` is organized into `edit/`, `ink/` and
  `ui/` folders instead of two 800–1250-line files; legacy JSON helpers and dead code were
  removed.
- **Shared host runtime (`hostkit/`):** PDF viewport rendering, low-res gesture sheet,
  continuous-page thumbnails and PDF export prep now live in one package used by both Android
  and Linux hosts, leaving each platform shell responsible only for storage I/O and its event
  loop. `bnpdf` consumes `bn.Page`/`bn.Stroke` directly instead of duplicate export structs.
- **PDF export correctness:** exporting a multi-page PDF now inflates lazy pages first, so ink
  on pages that were never opened is included in the annotated copy.
- **Lint/dead-code clean:** `blood-lint.json` enables the lexicon lints (zero findings) and
  `blood lint --dead` reports none. Only the 17 Lucide icons actually used are baked/uploaded,
  and palette colours are compile-time constants. 35 pure-Blood host tests pass.

## v0.6.1 — fix Android fling rendering loop.

- **Kinetic fling now visibly animates on Android:** frame ticks advanced the pure-Blood
  inertia state directly after `route_with`, but the UI scene still looked idle, so
  `Surface.frame_with` skipped drawing until the next touch (state advanced, screen froze, then
  teleported on tap). Tick frames that step a fling or upgrade preview tiles now invalidate the
  scene before presenting; the host requests the next frame only while the fling/preview
  work is active, so the render loop is never kept busy permanently.
- **Screenshots moved out of this repo:** images now live in
  [paperbenni-bot/assets](https://github.com/paperbenni-bot/assets) under `bloodnotes/` and are
  linked from the README and website; they are refreshed only for major visual releases, not
  on every app release.

## v0.6.0 — pure-Blood kinetic fling (camera inertia), no platform physics glue.

- **Flick to scroll:** lifting a finger after a fast pan now hands off to a pure-Blood inertia
  integrator shared by Android and Linux. A short timestamped ring buffer of camera positions
  estimates release velocity (weighted secant estimate over the last 100 ms, newest weighted
  highest); holding still before lifting naturally decays the velocity to zero, slow drags and
  `reduce_motion` never start a fling. Exact exponential decay (`k = 4.2/s`, 110–6000 dp/s
  clamp, stops below 18 dp/s) is integrated per frame; hitting a page/strip edge zeroes that
  axis. Any new touch, pinch, layout/page navigation or Back cancels inertia immediately.
- **Works everywhere a pan works:** single-finger drags, two-finger pans, zoomed single-page
  panning, and continuous vertical/horizontal page scrolling. A fling keeps the cached
  PDF/tile gesture transform alive (preview tiles for newly exposed cells, cached PDF sheet),
  then settles on the page nearest the viewport centre and hands off to the crisp render and
  the frame-budgeted tile upgrade.
- **No Android `VelocityTracker`/`OverScroller` shim needed:** velocity and decay live in
  `core/edit/fling.blood` next to the camera, so desktop and Android share the exact same feel.
  Android steps inertia from its existing `EV_TICK` display link; Linux uses a self-perpetuating
  `Cmds.after(8 ms, FlingTick)` timer (and `TileTick` for post-pan preview upgrades). The host
  mechanisms are tiny (`fling_host_ticks` flag + tick call).
- Added 4 focused tests (34 total): flick start/decay/edge stop, hold/slow/reduce-motion
  rejection, touch-cancel + two-finger hand-off, and continuous cross-page fling + timer vs
  host-tick scheduling.

## v0.5.0 — continuous PDF pages, high-zoom panning performance pass, preview tiles.

- **Continuous pages:** PDF notebooks now open as a **vertical stack of pages** by default
  (scroll straight through the document instead of pressing arrows). The layout button in the
  page pill cycles **Single page → Vertical → Horizontal (side by side)** and the choice is
  saved per notebook (`layout` in `notebook.json`). The active page is whichever page is
  nearest the viewport centre after scroll settles; the crisp PDF viewport + ink tiles always
  follow it. Neighbouring PDF pages use cached 800 px previews and neighbouring ink uses cached
  512 px previews (LRU-bounded), so you can read and scroll through pages with annotations
  visible everywhere. Pressing a stylus/eraser on any visible page draws on that page directly
  (`PressAt`); Prev/Next/Add scroll to the target page, keeping the current zoom; pinch zoom
  stays anchored on the viewport centre; two-finger pan at fit zoom scrolls the strip instead
  of flipping pages.
- **High-zoom panning is much lighter:**
  - Pure pan gestures now bake missing tiles as **128 px previews immediately**, then upgrade
    them to 256 px within a **4 ms-per-frame CPU budget** (progressively over the next frames,
    so no frame stalls while scrolling). Flash/preview content is replaced by crisp tiles
    automatically; hosts keep scheduling ticks while upgrades are pending.
  - A **spatial index per page** (48 pt cells, flat linked lists, persistent across zoom
    changes, updated incrementally on new strokes) finds only strokes overlapping a tile
    instead of walking every stroke/point per pan event.
  - **Empty tiles are recognised and skipped** — no raster pass, no upload, no image slot.
  - **Rasterizer fast paths:** fully opaque pen core triangles overwrite pixels directly (no
    destination read/blend), constant-alpha triangles skip alpha interpolation.
  - **Android prepares tiles once per rendered frame (`EV_TICK`)** instead of once per
    historical stylus/finger sample, and skips grid bookkeeping during wet drawing; fast
    flicks no longer do tile work multiple times per frame.
- **Measured here (Linux headless, lavapipe, cold process including start-up):** dense
  PDF page with 10,000 strokes at 800% zoom, 40 pan increments: **0.69 s** with preview
  pipeline vs **1.54 s** when every pan bakes full tiles synchronously; 35-step continuous
  scroll across a 3-page PDF **0.39 s**; cold 10,000-stroke paper page 0.71 s, 88-tile
  1600×2560 @ 400% flood page 1.24 s.
- 35 pure-Blood host tests (kinetic fling velocity/decay/cancel, continuous geometry/clamp/scroll,
  PDF default layout, PressAt drawing on a non-active page, per-page revisions, plus previous
  ink/archive tests).

## v0.4.1 — high-zoom tile cache fix, full-page PDF gesture sheet, faster wet drawing.

- **Fixed high-zoom flicker, missing rectangles and misplaced stroke fragments:** at 400% on
  high-resolution tablets the screen can show more than 64 tiles (e.g. 8×11 = 88 tiles on a
  1600×2560 physical viewport). The LRU cap evicted tiles still referenced by the current grid,
  freed their image slots and let later uploads reuse those ids — producing missing cells,
  stroke pieces from another tile and constant rebuild thrash. The cache cap is now
  `visible_grid + 8` and eviction never touches a tile claimed for the current tick; draw
  calls during an active wet stroke return before any grid bookkeeping.
- **Long pans inside one gesture no longer reveal blank PDF margins:** every PDF page also
  gets a cached full-page low-resolution texture (max side 1024 px). During a pan/zoom gesture
  it sits under the transformed viewport texture, so margins exposed by a long pan or
  zoom-out show the complete page immediately (crisp viewport region on top, low-res sheet
  underneath); settling still re-renders the viewport at full resolution. Pure pan gestures
  also refresh the ink tile grid incrementally, so ink does not leave blank cells while
  panning.
- Added `--size WxH` (agent/benchmark surfaces, e.g. `--size 800x1280 --exec "open 0; zoom 4"`)
  and CI smoke checks for the 88-tile zoom case, the 10k-stroke flood page and the
  pan-gesture sheet.

## v0.4.0 — Notewise-class ink engine: variable-width ribbon meshes + tiled dry-ink cache.

- **Brush geometry** — every stroke is now one filled, variable-width ribbon polygon:
  centripetal Catmull-Rom centreline with clamped neighbour knots, adaptive flatness
  tessellation, pressure-driven radius, round caps, and a two-rail anti-aliasing fringe.
  The same tessellator feeds live GPU triangles and the CPU dry-ink rasterizer.
- **Wet/dry split** — committed ink lives in page-anchored 256 px tiles (physical-pixel exact,
  one tile = 256 display pixels; transparent overlay above paper/PDF). While writing, only the
  active stroke, its memoized finalized head, and a fading temporary predicted tail are
  tessellated. Long wet strokes re-tessellate at most the last few samples per frame.
- **Scales to huge pages** — tile rasterization is incremental: a finished pen stroke is
  composited only into the tiles it touches; highlighters re-bake only touched tiles (so they
  stay under existing pen ink); undo/erase mark tiles stale and rebuild lazily. Frames draw a
  handful of tile images, so cost is independent of vector count.
- **Input** — Android now consumes every coalesced historical stylus sample with its pressure
  in time order; capture radius adapts to zoom; pressure uses a distance-adaptive filter;
  zoomed-in writing keeps sub-pixel detail.
- **Measured here (Linux headless, lavapipe Vulkan, 411×860@2x, cold process):** a 2,500-stroke
  / 30,000-point page renders in **0.46 s**; a 10,000-stroke / 120,000-point scribble-flood
  page renders in **0.66 s** (base start-up 0.29 s). The same 10,000-stroke page through the
  old vector-every-frame path takes 3.04 s and a 125 ms GPU submit — tiles are 4.6× faster cold
  and make per-frame cost constant. Full details and honest limits are in
  [How ink scales](README.md#how-ink-scales).
- Keeps v0.3.0's zoom to 3200%, gesture-time cached PDF/tile transforms, aspect-correct PDF
  pages, the single “+” menu with linked/embedded PDFs, `.bnote` v2 lazy-page archives (no
  legacy format support), and versioned releases with in-app updates.
- Covered by 26 pure-Blood host tests plus CI APK/Linux builds and PDF/archive smoke checks.
  Still to come: PDF text search, share sheet, lasso, text boxes, notebook rename/delete,
  partial eraser, true multiply highlighter blend (see Roadmap).

**Upgrading from v0.2.1 or earlier:** those builds were signed with a different throwaway CI
key, so Android will refuse to install over them. Uninstall once. Every release from v0.2.2
on uses the same release signing key, so in-app updates work from v0.2.2 onward.

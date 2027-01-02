# Guide

## Using Bloodnotes

1. **Pick a notes folder.** On Android the first screen asks for a folder using the system
   document picker. Choose a folder in shared storage — for Syncthing, use your synced folder.
   Linux defaults to `~/Notes` (or `~/Bloodnotes` if that legacy folder already exists; override
   with `--folder DIR`).
2. **Create or import.** The home screen has search, folder cards and a grid of real rendered
   note thumbnails; tap **•••** on a note for Rename / Move to folder / Delete, or on a folder
   to rename/delete it. Tap the **gear** for Settings (Notes folder, check for updates, website).
   Tapping Search or any dialog text field (New folder, Rename, Move) opens the Android keyboard
   through the hidden-EditText IME bridge, with caret and selection synced back to the field.
   Tap **+** for **New note** (opens the Blank / Ruled / Grid / Dots template picker), **New
   folder**, or **Import PDF** (with a **Link file / Embed in note** choice underneath; embedded
   PDFs live inside the `.bnote` archive, linked PDFs stay ordinary files in the folder).
   Nested folders show tappable breadcrumbs back to any ancestor; use a folder's ••• sheet to
   rename, recolour, **Move folder** into another folder (or top level; cycles are rejected) or
   delete it. Note and folder cards use compact responsive columns (up to 8 on large tablets).
   The top search bar searches the whole library — notebook/page titles, typed text boxes,
   archived page text and PDF text extracted from imported PDFs — and lists matching pages with
   snippets; tap a page result to open that notebook at the exact page. Search indexing fills in
   incrementally while you type, and the result list (like the editor search results) scrolls
   and flings with pure-Blood kinetic physics.
   Folders and membership persist in `library.json` beside the notes; thumbnails are cached
   under `~/.cache/bloodnotes/thumbs` on Linux or app-private storage on Android. A notebook
   opens and is saved as `<slug>-<id>.bnote`.
3. **Write, draw, add text and select.** Pen, highlighter and shape-fill palettes are editable
   and saved in `library.json`; tap an unselected swatch to choose it, or tap the already-selected
   swatch again to open the HSV color picker (saturation/value square, hue bar, old/new preview
   and hex value) and replace that palette slot. Pen, highlighter and text have three sizes.
   The shapes button offers **Line**, **Ellipse**, **Rectangle** and **Triangle** tools with a
   live drag preview. Shape tools show two palettes: an **outline-only stroke palette** and a
   filled **fill palette** with a **No fill** swatch; closed shapes (Ellipse, Rectangle,
   Triangle) store and render both stroke and fill, while Line stays outline-only. The eraser
   options pill switches between **Whole** (strokes under the eraser are tinted red as a
   preview and removed on release; Cancel discards) and **Partial** (the eraser trims/splits
   strokes around its disc with a live preview while dragging).
   The select button offers **Lasso** and **Rectangle** selection: loop or box around strokes
   and text boxes (selected objects are tinted with a bounding box, eight compact scale handles
   — four corners and four side midpoints — and a rotate knob for strokes and text boxes). With
   a selection active the options pill shows an outline-only stroke palette
   to recolor selected ink/text and, for selected closed shapes, the fill palette (including
   No fill) to refill them; each change is one undo step, and tapping the currently applied
   swatch opens the picker and applies the replacement to the selection. Drag inside
   to move; drag a corner to scale freely from the opposite corner (it snaps to the original
   aspect ratio when dragged near the diagonal); drag a side midpoint to scale only that axis;
   tap **Aspect** in the options pill to lock the aspect ratio for uniform scaling from the
   opposite corner/edge; or drag the knob to rotate strokes and text boxes. Corner scaling a
   text box combines both axis factors so shrinking it never grows the font or wrapped block
   height. In vertical or horizontal continuous layouts, dragging a selection past a page edge
   keeps it clamped until the entire selection fits on the adjacent page, then follows the pointer
   onto that page; releasing moves it with one two-page undo step. Everything is page-clamped,
   previewed cheaply, and committed as one undo step; press the icon-only trash button (hold it
   for the Delete selection tooltip) to remove the selection. A three-dot button beside the
   selection opens a pie menu immediately on press: release quickly to keep it open for clicking
   an entry, or slide off/hold and drag toward an entry (a soft cone gradient from the center
   follows your finger) and release to trigger it. The menu has **Copy**, **Duplicate** and
   **Cut**; press and hold on empty canvas for a single-entry **Paste** pie. Duplicate/Paste
   offset and select the new copies; Duplicate, Cut and Paste are single undo steps for strokes
   and text boxes. A single finger tap on empty canvas toggles the UI after a short double-tap
   window, and a double finger tap toggles 2x zoom at the tapped point. Tap empty space, switch
   tools or press Back to clear. Hold any tool/subtool/mode/delete/top-bar button for an anchored
   tooltip; the top bar order is Back, Search, Pages, then the three-dot document menu at the
   right. The **T** text tool places editable text
   boxes: tap empty page space to create one or tap an existing box to edit it inline on the
   page using pkg/ui's real multiline editor (native caret/selection, Shift/Ctrl/word/line
   selection, clipboard, undo/redo, IME preedit, Enter newlines); the Android keyboard opens as
   soon as the box starts editing (or desktop keys type). Pick a pen colour and text size in the
   options pill, drag the width handle on the right edge of the active box to resize its wrap
   width while height follows the draft (font size stays fixed), press Done/check or Back to
   commit (one undo step), or Delete to remove the box. Tapping outside the active box commits
   and dismisses editing first; a second tap starts a new box. Text wraps to its box width using
   the same measured layout as selection bbox/hit-testing, thumbnails/page previews and
   annotated PDF export (real selectable text). On Linux, editing a rotated box opens it upright
   and restores its angle on commit. If you use a stylus, holding its barrel button
   temporarily turns the pen into an eraser (including mid-stroke) and releasing returns to the
   selected pen/highlighter. On Linux desktop, X11/XWayland is the default: the app uses XInput
   2.4 on a second XCB connection for tablet pressure, eraser tip and barrel button without
   needing raw input permissions (readable evdev tablet devices remain a fallback for native
   Wayland/older X servers), and the window manager draws minimize/maximize/close decorations.
   A mouse uses 0.55 pressure. Settings has a **Native Wayland window** toggle on Linux (grayed
   out on Android): it is experimental because `pkg/ui`'s Wayland shell has no touchscreen,
   pen/tablet or touchpad-pinch input yet — tracked upstream in
   [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968) — and GNOME draws no
   window controls on native Wayland. Toggling saves the preference and asks you to restart
   Bloodnotes.
   Undo/redo keeps 40 steps per page. Pen width follows stylus pressure and each stroke is
   drawn as a smooth filled ribbon; settled highlighter curves render as one clean alpha layer.
   **New notebook** asks for a name and uses the same paper builder as the page dialogs:
   Blank / Ruled / Grid / Dots / Music templates, Sparse / Normal / Dense template spacing,
   A4 / A5 / A6 / Letter / Legal / B5 page sizes and portrait/landscape orientation. Each page
   stores its own template, density and size, so mixed documents work naturally: the **Pages**
   sheet (top-bar four-square button) is a virtualized, kinetic-scrolling grid of real page
   thumbnails (per-page cached on later opens) where you can jump to a page, rename it, restyle
   a paper page (template, density, size/orientation; resizing scales ink and text as one undo
   step), delete it (PDF pages keep a stable PDF-page mapping; the original PDF file is
   untouched), add a page or cycle the layout (**Single page → Vertical stack → Horizontal side
   by side**; PDFs default to vertical and the choice is saved in notebook metadata). **Add
   page** preselects the current page's template, density and size and lets you pick the
   placement (end, beginning or before the current page), a duplicate of the current page or any
   paper template. Mixed-size pages and PDFs keep their real aspect ratios on screen and on
   export. The zoom pill (50–3200%; tap the percentage to fit) is transient: it sits above the
   bottom colour bar on the right with the current page number and zoom controls, appears after
   an actual scroll, zoom or page move (drag, fling, pinch, page jump or scrubber), and fades
   out 1.2 s after activity stops. Tap the page number in that pill for a Go to page dialog with
   a numeric keyboard.
   On desktop use Ctrl/Cmd + wheel to zoom, or Ctrl/Cmd + `=` / `-` / `0` to zoom in, out or fit;
   plain mouse wheel scrolls continuous layouts, pans a zoomed page, or turns pages at fit zoom.
   Cmd/Ctrl+Z and Cmd/Ctrl+Shift+Z undo/redo, Esc goes back and Delete/Backspace removes the
   selection. Fingers scroll by default; tap the finger toggle (`G`) to draw with a finger, or
   the stylus toggle (`Shift+G`, shown only after a stylus is detected) to switch the stylus
   between drawing (default) and scrolling. On Linux X11/XWayland, touchscreens pan with one finger (X11
   pointer emulation) and pan/pinch with two fingers, trackpad two-finger pinch zooms, and
   two-finger horizontal swipes pan horizontally; desktop mouse wheel scrolls home/template
   scroll views, home/editor search results, the page manager and the editor canvas. Native
   Wayland touch/tablet/pinch support is still pending in `pkg/ui` (upstream
   [#14968](https://github.com/anomalyco/blood/issues/14968)), which the Settings toggle warns
   about. Committed ink is cached in tiles, so pages
   packed with handwriting and scribble fills stay responsive.
   In continuous layouts just scroll to the next page; the page nearest the centre becomes active
   and crisp, neighbours show low-res previews, and pressing a stylus on any visible page writes
   on that page. A full-height draggable pill on the right edge scrubs absolute page position
   (top = first page, bottom = last), settles the active page on release, and fades out 2.5 s
   after scroll/zoom activity. Flick and lift a finger to fling
   with inertia — single-finger and two-finger pans both coast, stop at the strip edges, and
   cancel as soon as you touch again. Holding still before lifting does not fling; reduce-motion
   disables inertia.
   The bottom toolbar has separate **finger** and **stylus** draw/scroll toggles. Fingers scroll
   by default and can be switched to draw/erase with the active tool (so phones without a
   stylus can draw with a finger); the stylus draws by default and its toggle appears only
   after a stylus or eraser tip is actually detected, then independently switches it between
   drawing and scrolling. On narrow screens both the toolbar and the options pill scroll
   horizontally by dragging or using the mouse wheel, so every button and palette swatch stays
   reachable without shrinking hit targets. Press
   and hold either toggle (or any tool) to see a tooltip anchored directly above (or below) the
   button — the same reusable hold tooltip works on every toolbar tool, toggle, subtool, mode
   chip, Delete and top-bar action. Fingers scroll by default while a stylus draws, and two
   fingers always pan and zoom simultaneously (pinch deadzone filtering keeps two-finger
   scrolling from jittering the zoom). A single finger tap in the editor hides or shows all UI
   chrome. On Android hiding chrome also enters immersive fullscreen and hides the status and
   navigation bars; hiding chrome frees the top/bottom editor bars so 100% fit fills the newly
   available content area and showing chrome shrinks it back, with ink and camera kept aligned
   to the same geometry (shrinking/hiding chrome or Android keyboard insets invalidate the PDF
   camera too, so PDF and ink can never drift apart). Stylus taps draw or erase when the stylus
   mode is set to draw (the default). The search button at the left of the top bar, immediately right of
   Back, opens an in-notebook search panel: matches in page titles, typed text boxes
   and PDF text show snippets, tapping a result jumps to that page, and dragging the result
   list scrolls it with kinetic fling instead of drawing on the page.
4. **Annotate a PDF.** Use **+ → Import PDF** (Android opens the document picker; Linux uses
   zenity or `--import-pdf file.pdf`), or simply drop a `.pdf` into the notes folder.
   A PDF-backed notebook appears with one page per PDF page; write with the same tools. The page
   is rendered from the original vector PDF for the current zoom/pan and ink stays vector on top.
   While a pan/zoom gesture is active the cached PDF viewport and cached ink tiles are moved and
   scaled by the UI with no PDFium calls; a cached full-page low-res PDF sheet underneath fills
   any margin exposed by a long pan or zoom-out, and pure pans refresh ink tiles incrementally.
   On settle everything refreshes at full physical resolution. Rendering runs asynchronously on
   a background worker; only the current page's viewport texture is drawn (transformed while its
   camera is older than the view), so a previous page's texture never flashes across the stage
   during zoom or scroll. While scrolling or flinging, full-page PDF renders for the active and
   visible pages are queued in the background at the current zoom DPI (active page first,
   ahead of low-res neighbor thumbnails), uploaded at most one texture per frame, and drawn
   page-anchored as soon as ready before the fling settles; the crisp viewport texture still
   takes over once settled. Continuous layouts keep a per-page ink tile cache for every visible
   page: non-active pages start from previews/thumbnails while moving and upgrade to
   full-resolution ink tiles at the current zoom DPI after settle, while zoom settles keep the
   old grid visible until the new full grid swaps in atomically. Adjacent/visible PDF pages
   also stay cached as full-page high-resolution textures (up to 2048 px, bounded cache).
   Adding a ruled page with **Add page** in a PDF notebook keeps PDF pages' exact PDF page
   indices; write on paper pages like any paper page. Tap the top-right three-dot document menu
   and choose **Export annotated PDF** to export a copy of the annotated PDF: Android opens the
   system document save picker and interactive Linux asks with a zenity save dialog (the CLI
   `--export-pdf` flag still writes automatically into the folder). The same document menu can
   rename the document, move it to another folder, or delete it. The original text and links
   are kept, every stroke is added as real PDF paths, and added paper pages become new PDF pages
   with their ink. Text boxes are added as real PDF text objects too. Export is disabled for
   paper-only notebooks. The search button in the editor (and the home top search bar) also
   searches extracted PDF text and jumps to matching pages.
5. **Sync.** On Linux point `--folder` (or `~/Notes` through a symlink) at the same
   Syncthing folder you picked on Android. Opening the library on Android reloads the folder from
   disk, so changes synced from your desktop appear there.

## File format

`.bnote` v2 is a ZIP archive (deterministic writer, no legacy JSON support):

- `notebook.json` — metadata: `id`, `title`, `template` (0 blank, 1 ruled, 2 grid, 3 dots),
  `page_w`/`page_h` (logical page size in points; PDF notebooks use the PDF's first page size so
  landscape/Letter PDFs aren't stretched), `pages` count, `layout` (0 single, 1 vertical,
  2 horizontal, 255 automatic), `pdf` name, `pdf_pages`, `pdf_embedded`, timestamps.
- `pages/00000.ink`, `pages/00001.ink`, … — one DEFLATE-compressed JSON page payload per page
  (`strokes` → `points`: `x`, `y` page points, `p` pressure 0–1; `tool` 0 pen / 1 highlighter;
  `color` 0xRRGGBB; `size` points; optional `fill` 0xRRGGBB or `FILL_NONE` and `shape`
  0 freehand / 1 line / 2 ellipse / 3 rectangle / 4 triangle for shape strokes; plus `texts` →
  `{x, y, w, text, size, color, rot}` editable text boxes, `template` and `title`; older page JSON
  without `texts`/shape fields decodes to defaults and an empty text list). `library.json` stores
  folder metadata, notebook-to-folder assignments and the editable `pen_palette`, `hl_palette`
  and `fill_palette` color arrays (missing palettes fall back to built-in defaults). Opening a
  notebook reads only `notebook.json`; a page is
  inflated only when shown; saving rewrites metadata + loaded pages and leaves untouched
  entries' compressed bytes as they were. A 500-page PDF book therefore opens instantly and
  carries only a small metadata blob plus whatever ink pages exist.
- `embedded.pdf` (optional) — the original PDF bytes, stored uncompressed. It is used when
  `pdf_embedded` is true; linked notebooks instead read the sibling `.pdf` file in the folder.

One archive per notebook makes sync and recovery simple: copy the folder and your notes (and
embedded PDFs) are backed up. `*-annotated.pdf` files are exports and are never turned into
notebooks.

## Ink engine and performance

- **Vector source of truth.** Each stroke stores its samples `(x, y, pressure)`. Rendering fits a
  centripetal Catmull-Rom centreline (clamped neighbour knots), adaptively flattens it, offsets
  by a pressure-driven radius and closes it with round caps and an anti-aliasing fringe — one
  filled polygon per stroke instead of per-segment capsules. Closed shapes with a fill emit a
  convex fill triangle fan before their outline ribbon (and PDF export writes a matching filled
  path object before the stroke paths).
- **Wet ink is separate.** The active stroke is drawn as GPU triangles. Once a wet stroke grows
  past 12 samples, its finalized head is memoized at 8-sample checkpoints and only the short
  tail (with an optional temporary predicted extension, never saved) is rebuilt per frame.
- **Dry ink is tiled.** Committed strokes are rasterized by the same tessellator into 256×256
  transparent page-anchored tiles at exact 1:1 display pixels. Only visible tiles are baked.
  Appending a pen stroke composites just that stroke into the tiles it touches; appending a
  highlighter re-bakes only touched tiles so highlighters stay under existing pen ink; undo and
  erase mark tiles stale and rebuild them when visible; the cache holds the visible grid + 8
  tiles and is released when leaving the editor. Blank cells (no stroke intersects them) are
  detected via a per-page 48 pt spatial index and skipped entirely (no raster, no upload).
- **Fast panning.** A pure pan bakes missing cells as 128 px preview tiles immediately, then
  upgrades them to full 256 px tiles within a 4 ms per-frame CPU budget; hosts keep ticking until
  crisp. The per-page spatial index persists across zoom changes and is updated incrementally by
  new strokes; opaque pen-core triangles overwrite pixels directly; Android runs tile
  preparation once per frame instead of once per historical pointer sample.
- **Kinetic fling and multi-page ink.** A pure-Blood implementation matching Android's native
  scrolling: release velocity comes from Android's LSQ2 velocity tracker (unweighted quadratic
  fit over a 100 ms horizon, 20 samples, 40 ms stop-gap clearing, 50 dp/s minimum, 8000 dp/s
  maximum) and position follows `SplineOverScroller`'s cubic deceleration spline (`friction
  0.015`, `INFLEXION 0.35`, `DECELERATION_RATE = ln(0.78)/ln(0.9)`) with `SPLINE_TIME`
  edge-duration clamping. It respects `reduce_motion`, cancels on touch/pinch/navigation, and
  settles on the nearest page for continuous layouts. Ink is cached per visible page; after the
  camera settles every visible page upgrades to full-resolution tiles at the current zoom/DPI,
  and zoom changes build the replacement grid behind a single scaled fallback grid before
  swapping atomically (no low-res flash or preview/tile overlay).
- **Background PDF rendering.** PDFium viewport renders, full-page low-res gesture sheets,
  continuous-page thumbnails and full-page high-resolution scroll renders run on a dedicated
  worker thread in the `bnpdf` C shim (all PDFium calls share a global mutex); the UI thread
  only submits requests, polls results and uploads finished textures, with a shared budget of
  at most one large PDF texture upload per frame. Viewport textures carry their
  notebook/page/camera signature, so the UI draws only the active page's texture (with a stale
  same-page texture transformed under the fallback sheet until the crisp render arrives).
  Full-page renders for visible pages are prefetched during panning/flinging (active first)
  and appear page-anchored as soon as ready, even before the kinetic scroll settles.
- **Input on Android.** The patched host forwards every historical (coalesced) stylus sample in
  time order with its pressure. Capture distance adapts to zoom and pressure gets a
  distance-adaptive low-pass filter.
- **Input on Linux.** Desktop sessions default to X11/XWayland for window-manager decorations;
  `linux/host_linux.c` adds an XInput 2.4 bridge (tablet pressure/eraser/barrel, touchscreen
  pan/pinch, touchpad pinch and horizontal scroll, live window viewport) with readable evdev
  devices as fallback. Settings can opt into native Wayland for the next launch (grayed out on
  Android, with a warning linking upstream
  [#14968](https://github.com/anomalyco/blood/issues/14968) because native Wayland has no
  touch/tablet/pinch yet). Wheel scrolling, Ctrl/Cmd+wheel smooth zoom, keyboard tool shortcuts
  (P/H/E/T/S/V/G, Shift+G for stylus mode, L/O/R/Y, Q/W, Shift+E), hover shortcut tooltips, Ctrl/Cmd+Z /
  Ctrl/Cmd+Shift+Z, Esc and Delete/Backspace cover desktop navigation.
- **Shared Android/Linux host flows.** `hostkit/runtime.blood` implements archive/page byte
  loading via host callbacks, folder load/save, PDF open/export, search indexing, home/page
  thumbnails and lazy-page followups once for both hosts; platform packages supply only
  storage, update-install and UI-shell adapters.
- **Benchmarks from the Linux headless build (lavapipe, 411×860@2x, cold):** `home` 0.28 s;
  `stress` (2,500 strokes / 30,000 points) 0.49 s; `flood` (10,000 strokes / 120,000 points)
  0.71 s; 88-tile 1600×2560 @ 400% flood page 1.24 s; flood at 800% with 40 pan increments and
  preview tiles 0.72 s; dense PDF page with 10,000 strokes at 800% with 40 pan increments
  0.69 s (vs 1.54 s forcing full-tile bakes every pan); 35-step continuous scroll through a
  3-page PDF 0.39 s.
- **PDF gesture sheet:** every PDF page has a cached full-page low-resolution texture (max side
  1024 px) drawn under the transformed viewport texture while panning/zooming, so long pans
  never expose blank PDF margins.
- **Limits:** wet highlighter compositing is translucent source-over (no multiply blend mode
  in `pkg/ui`; settled dry tiles/previews/thumbnails composite each stroke as one max-coverage
  union and PDF export uses Multiply), tessellation runs on CPU into one GPU batch, ink
  preview/tile rasterization still runs on the UI thread (budgeted per frame; PDF rasterization
  runs on its background worker), non-active pages show previews/thumbnails while scrolling and
  upgrade to full-resolution ink tiles after settle, the full tile cache is per visible page,
  PDF/text search indexing extracts one notebook per host tick, and a pinch-zoom-out in
  single-page layout can show un-cached ink margins until settle (PDFs show the low-res
  full-page sheet underneath).

## Agent control (Linux)

```sh
./bloodnotes-linux --demo editor --headless-render editor.png --frames 2

./bloodnotes-linux --folder /tmp/notes --exec "new ruled; title Field notes; tool pen;
  color 1; stroke 0.2,0.3,0.6 0.35,0.4,0.8 0.5,0.35,0.5" --save --dump

./bloodnotes-linux --folder /tmp/notes --import-pdf examples/lecture.pdf \
  --exec "open 0; tool pen; stroke 0.1,0.1,0.5 0.2,0.15,0.8" --save --export-pdf \
  --headless-render pdf.png --frames 2
```

Commands: `demo <name>` (`home`, `editor`, `highlight`, `eraser`, `zoom`, `page2`, `grid`,
`dots`, `templates`, `empty`, `folder`, `plus`, `stress`, `flood`, `live`), `home`, `templates`,
`new <blank|ruled|grid|dots>`, `open <index>`,
`title <text>`, `page <n>`, `prev-page`, `next-page`, `add-page`,
`tool <pen|highlighter|eraser|line|ellipse|rect|triangle|lasso|select-rect|text>`, `color <i>`, `triangle x0,y0,x1,y1`, `eraser-mode <whole|partial>`,
`size <i>`, `zoom <f>`, `pan <x> <y>`, `layout <single|vertical|horizontal>`,
`gesture-pan <dx> <dy>`, `gesture-end`, `undo`, `redo`, `stroke x,y,p ...` (normalized page
coordinates), `erase x,y`, `text <nx> <ny> <content...>` (places a committed text box),
`search <query>`, `search-open` (editor search panel), `finger` (toggle finger draw/scroll;
alias `hand`), `stylus` (toggle stylus draw/scroll), `stylus-seen` (simulate stylus detection),
`finger-hold` / `stylus-hold` (show the anchored toggle tooltips), `text-edit <nx> <ny> <content...>` (edit
inline), `select-rect <nx0> <ny0> <nx1> <ny1>`, `selection-move <dx> <dy>`,
`selection-move-preview <dx> <dy>`, `selection-scale <k>`, `selection-rotate <deg>`,
`selection-cancel`, `fill-color <i>`, `palette <pen|hl|fill> <i> <RRGGBB>`,
`picker [pen|hl|fill]`, `scroll <pages|home-search|editor-search|toolbar|options> <dy>`, `folder-inside <name>`,
`folder-move <from> <to|root>`, `folder-open <name>`, `folder-root`. `--save` persists the
changed notebook, `--export-pdf` writes the annotated PDF into the folder, `--import-pdf FILE`
copies a PDF into the folder, `--embed-pdf` embeds it in the note, and `--dump` prints the
document JSON without opening a window. `--preview-zoom R` / `--preview-pan DX,DY` leave a
gesture active for the final render (cached PDF/tile textures transform without re-rendering).
`--exec-live "cmds"` runs commands after opening the window and refreshes the tile cache
between each one (tests incremental append/highlighter/erase paths). `--no-tiles` forces the
vector fallback renderer. `--size WxH` sets the logical viewport size (e.g.
`--size 800x1280 --exec "open 0; zoom 4"` produces a 1600×2560 physical viewport at 2× with
88 visible tiles).

## Roadmap

- **Next** — velocity-aware tile prefetch; share sheet on Android; PDF outlines; richer text
  fonts; per-page tile cache persistence across long jumps; native Wayland touch/tablet/pinch
  once `pkg/ui` resolves [anomalyco/blood#14968](https://github.com/anomalyco/blood/issues/14968).
- **Later** — true multiply-blended wet highlighters in-app; images, handwriting OCR, tape,
  audio, optional infinite canvas, scribble-to-fill shapes.

## Building

```sh
blood pkg fetch && blood check && blood test
./scripts/build-linux.sh                                      # self-contained build/bloodnotes-linux (PDFium embedded)
./scripts/build-appimage.sh                                   # build/bloodnotes-linux.AppImage (needs appimagetool)
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # build/bloodnotes.apk
```

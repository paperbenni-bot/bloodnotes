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
3. **Write, draw, add text and select.** Pen and highlighter have their own palettes and three
   sizes. The shapes button shares the pen colour/size palette and offers **Line**, **Ellipse**
   and **Rectangle** tools with a live drag preview; shapes are saved as ordinary pen strokes.
   The select button offers **Lasso** and **Rectangle** selection: loop or box around strokes
   and text boxes (selected objects are tinted with a bounding box, corner scale handles and a
   rotate knob; text-only selections hide the rotate knob). Drag inside the selection to move
   it, drag a corner to scale uniformly, or drag the knob to rotate (page-clamped, previewed
   cheaply and committed as one undo step); press Delete in the options pill to remove the
   selection. Tap empty space, switch tools or press Back to clear. The **T** text tool places
   editable text boxes: tap empty page space to create one or tap an existing box to edit it
   inline on the page — the wrapped draft and caret render in place while the Android keyboard
   opens through the IME bridge or desktop keys type. Pick a pen colour and text size in the
   options pill, press Done/check or Back to commit (one undo step), or Delete to remove the
   box. Text wraps to its box width, appears in thumbnails/page previews, and is exported to
   PDF as real selectable text. If you use a stylus, holding its barrel button
   temporarily turns the pen into an eraser (including mid-stroke) and releasing returns to the
   selected pen/highlighter. Undo/redo keeps 40 steps per page. Pen width follows
   stylus pressure and each stroke is drawn as a smooth filled ribbon; the eraser removes whole
   strokes. The top page pill changes pages,
   adds a page and cycles the layout: **Single page → Vertical stack → Horizontal side by side**
   (PDFs default to vertical; the choice is saved in notebook metadata). Tapping the page
   number opens the **Pages** sheet: a virtualized, kinetic-scrolling grid that renders and
   caches only the page thumbnails currently visible (per-page cache files are reused on later
   opens) to jump to a page, rename it, delete it (PDF pages keep a stable PDF-page mapping; the
   original PDF file is untouched) or add a page; the indicator grows for 100+ page notebooks. The zoom pill (50–3200%; tap the percentage to fit) is
   transient: it sits above the bottom colour bar on the right, appears after an actual scroll
   or zoom (drag, fling, pinch, page jump or scrubber), and fades out 1.2 s after activity stops.
   On desktop use Ctrl/Cmd + wheel to zoom, or Ctrl/Cmd + `=` / `-` / `0` to zoom in, out or fit. Drag with a finger on Android, or a mouse on desktop, to pan
   when zoomed; with a stylus, drag on paper to write. Committed ink is cached in tiles, so pages
   packed with handwriting and scribble fills stay responsive.
   In continuous layouts just scroll to the next page; the page nearest the centre becomes active
   and crisp, neighbours show low-res previews, and pressing a stylus on any visible page writes
   on that page. A full-height draggable pill on the right edge scrubs absolute page position
   (top = first page, bottom = last), settles the active page on release, and fades out 2.5 s
   after scroll/zoom activity. Flick and lift a finger to fling
   with inertia — single-finger and two-finger pans both coast, stop at the strip edges, and
   cancel as soon as you touch again. Holding still before lifting does not fling; reduce-motion
   disables inertia.
   The hand/pencil icon at the right of the bottom toolbar switches one-finger behaviour between
   **finger scroll** (default) and **finger draw/erase**. Press and hold the icon to see a
   tooltip describing the current mode. In draw mode one finger draws or erases while two
   fingers pan and zoom simultaneously (pinch deadzone filtering keeps two-finger scrolling from
   jittering the zoom). A single finger tap in the editor hides or shows all UI chrome; in
   draw mode a still finger tap cancels the pending stroke and toggles chrome without leaving a
   dot. On Android hiding chrome also enters immersive fullscreen and hides the status and
   navigation bars; hiding chrome frees the top/bottom editor bars so 100% fit fills the newly
   available content area and showing chrome shrinks it back, with ink and camera kept aligned
   to the same geometry. Stylus taps always draw or erase. The search button at the far left of
   the top bar (before Back) opens an in-notebook search panel: matches in page titles, typed
   text boxes and PDF text show snippets, tapping a result jumps to that page, and dragging the
   result list scrolls it with kinetic fling instead of drawing on the page.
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
   during zoom or scroll. Continuous layouts draw non-active visible pages from cached 800 px PDF
   thumbnails and 512 px ink previews (LRU bounded) so pages remain readable while scrolling; the
   active page gets the crisp viewport texture and full-resolution tiles. When the active page
  has settled and the background worker is idle, up to two adjacent/visible PDF pages are
  prefetched as full-page high-resolution textures (max 2048 px, LRU 2) so scrolling reveals
  crisp neighbours instead of only low-res previews.
   Adding a page with **+** in a PDF notebook appends a ruled paper page after the PDF pages
   (PDF pages keep their exact PDF page indices); write on it like any paper page. Tap the share
   icon in the top-right of the editor to export a copy of the annotated PDF: Android opens the
   system document save picker and interactive Linux asks with a zenity save dialog (the CLI
   `--export-pdf` flag still writes automatically into the folder). The original text and links
   are kept, every stroke is added as real PDF paths, and added paper pages become new PDF pages
   with their ink. Text boxes are added as real PDF text objects too. The top-right export
   button is disabled for paper-only notebooks. The search button in the editor (and the home
   top search bar) also searches extracted PDF text and jumps to matching pages.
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
  (`strokes` → `points`: `x`, `y` page points, `p` pressure 0–1; shape strokes are stored as
  pen strokes; `tool` 0 pen / 1 highlighter; `color` 0xRRGGBB; `size` points; plus `texts` →
  `{x, y, w, text, size, color, rot}` editable text boxes, `template` and `title`; older page JSON
  without `texts` decodes to an empty list). Opening a notebook reads only `notebook.json`; a page is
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
  filled polygon per stroke instead of per-segment capsules.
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
- **Kinetic fling.** A pure-Blood implementation matching Android's native scrolling: release
  velocity comes from Android's LSQ2 velocity tracker (unweighted quadratic fit over a 100 ms
  horizon, 20 samples, 40 ms stop-gap clearing, 50 dp/s minimum, 8000 dp/s maximum) and position
  follows `SplineOverScroller`'s cubic deceleration spline (`friction 0.015`, `INFLEXION 0.35`,
  `DECELERATION_RATE = ln(0.78)/ln(0.9)`) with `SPLINE_TIME` edge-duration clamping. It respects
  `reduce_motion`, cancels on touch/pinch/navigation, and settles on the nearest page for
  continuous layouts.
- **Background PDF rendering.** PDFium viewport renders, full-page low-res gesture sheets and
  continuous-page PDF thumbnails run on a dedicated worker thread in the `bnpdf` C shim (all
  PDFium calls share a global mutex); the UI thread only submits requests, polls results and
  uploads finished textures. Viewport textures carry their notebook/page/camera signature, so
  the UI draws only the active page's texture (with a stale same-page texture transformed under
  the fallback sheet until the crisp render arrives).
- **Input on Android.** The patched host forwards every historical (coalesced) stylus sample in
  time order with its pressure. Capture distance adapts to zoom and pressure gets a
  distance-adaptive low-pass filter.
- **Benchmarks from the Linux headless build (lavapipe, 411×860@2x, cold):** `home` 0.28 s;
  `stress` (2,500 strokes / 30,000 points) 0.49 s; `flood` (10,000 strokes / 120,000 points)
  0.71 s; 88-tile 1600×2560 @ 400% flood page 1.24 s; flood at 800% with 40 pan increments and
  preview tiles 0.72 s; dense PDF page with 10,000 strokes at 800% with 40 pan increments
  0.69 s (vs 1.54 s forcing full-tile bakes every pan); 35-step continuous scroll through a
  3-page PDF 0.39 s.
- **PDF gesture sheet:** every PDF page has a cached full-page low-resolution texture (max side
  1024 px) drawn under the transformed viewport texture while panning/zooming, so long pans
  never expose blank PDF margins.
- **Limits:** in-app highlighter compositing is translucent source-over (no multiply blend mode
  in `pkg/ui`; PDF export uses Multiply), tessellation runs on CPU into one GPU batch,
  preview/non-active pages are intentionally lower resolution until they settle/become active,
  the full tile cache is per open page, ink preview/tile rasterization still runs on the UI
  thread (budgeted), PDF/text search indexing extracts one notebook per host tick, and a
  pinch-zoom-out in single-page layout can show un-cached ink margins until settle (PDFs show
  the low-res full-page sheet underneath).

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
`tool <pen|highlighter|eraser|line|ellipse|rect|lasso|select-rect|text>`, `color <i>`,
`size <i>`, `zoom <f>`, `pan <x> <y>`, `layout <single|vertical|horizontal>`,
`gesture-pan <dx> <dy>`, `gesture-end`, `undo`, `redo`, `stroke x,y,p ...` (normalized page
coordinates), `erase x,y`, `text <nx> <ny> <content...>` (places a committed text box),
`search <query>`, `search-open` (editor search panel), `text-edit <nx> <ny> <content...>` (edit
inline), `select-rect <nx0> <ny0> <nx1> <ny1>`, `selection-move <dx> <dy>`,
`selection-move-preview <dx> <dy>`, `selection-scale <k>`, `selection-rotate <deg>`,
`selection-cancel`, `scroll <pages|home-search|editor-search> <dy>`, `folder-inside <name>`,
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

- **Next** — velocity-aware tile prefetch; share sheet on Android; partial-stroke eraser; PDF
  outlines; per-page tile reuse across page switches; higher-res previews for non-active pages
  on demand; richer text fonts.
- **Later** — true multiply-blended highlighters in-app; images, handwriting OCR, shapes, tape,
  audio, optional infinite canvas, scribble-to-fill shapes.

## Building

```sh
blood pkg fetch && blood check && blood test
./scripts/build-linux.sh                                      # build/bloodnotes-linux + libpdfium.so
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # build/bloodnotes.apk
```

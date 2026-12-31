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
      text: Download APK v__VERSION__
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-__VERSION__.apk
    - theme: alt
      text: Download Linux v__VERSION__
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-__VERSION__-linux-x86_64.tar.gz
    - theme: alt
      text: Source on GitHub
      link: https://github.com/paperbenni-bot/bloodnotes
features:
  - title: Ink that stays vector
    details: Every stroke is a filled variable-width ribbon (Catmull-Rom centreline, pressure-driven width, round caps, anti-aliased fringe). Zoom from 50% to 3200% stays crisp, and long wet strokes only re-tessellate their tail while writing.
  - title: PDFs, annotated and exported as vectors
    details: Import a PDF (linked or embedded) and write on it; pages keep the PDF's aspect ratio and render from the vector source at physical display resolution. Export writes a copy of the original PDF with your ink added as real PDF paths, so text stays selectable.
  - title: Your folder, your files
    details: Each notebook is one .bnote ZIP archive in a folder you pick with Android's document picker or pass as --folder on Linux — metadata, one compressed entry per page (inflated only when shown), and optional embedded PDF. No database, no lock-in.
  - title: Sync with Syncthing
    details: Use a synced folder and edits made on either device show up on the other. Last writer wins per file; conflict copies stay separate files.
  - title: Stylus-first
    details: Pressure-sensitive pen width, stylus eraser button, finger-to-pan, and stylus-priority palm handling on Android. Mouse and trackpad work on desktop.
  - title: A real notebook
    details: Blank, ruled, grid and dot templates, multiple pages, whole-stroke eraser, 40-step undo/redo, zoom and pan, and an in-app updater copied from the Set game.
  - title: Handles scribble-filled pages
    details: Committed ink is cached in page-anchored 256 px tiles, updated incrementally per stroke and bounded by an LRU. Frames blit a few tiles regardless of whether a page holds 10 vectors or 120,000.
  - title: Built in Blood, agent-friendly
    details: Model, ink state machine, screens, updater UI and a text command language are pure Blood. The Linux build renders states headlessly to PNG for agents and tests.
---

## Screenshots

<div style="display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:18px;margin-top:18px">
  <figure style="margin:0"><img src="/screenshots/home.png" alt="Library" style="border-radius:18px"><figcaption>Library — three seeded notebooks</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/plus.png" alt="Plus menu" style="border-radius:18px"><figcaption>Plus menu — new note or import PDF, linked or embedded</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/pdf.png" alt="Annotated PDF" style="border-radius:18px"><figcaption>PDF notebook — highlighter + pen ink, exported as vector PDF</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/editor.png" alt="Editor" style="border-radius:18px"><figcaption>Editor — pressure ink, highlighter, options pill, toolbar</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/zoom.png" alt="Zoomed ink" style="border-radius:18px"><figcaption>160% zoom — strokes stay sharp</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/templates.png" alt="Templates" style="border-radius:18px"><figcaption>Template picker</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/highlight.png" alt="Highlighter" style="border-radius:18px"><figcaption>Highlighter palette</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/stress.png" alt="Stress demo" style="border-radius:18px"><figcaption>2,500 strokes on one page through the tiled ink cache</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/live.png" alt="Live wet stroke" style="border-radius:18px"><figcaption>Wet stroke: memoized head + live tail + fading predicted tip</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/folder.png" alt="Folder chooser" style="border-radius:18px"><figcaption>First-run folder chooser for Syncthing users</figcaption></figure>
</div>

## Download

- **Android (arm64-v8a, Android 9+):** [bloodnotes-__VERSION__.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-__VERSION__.apk)
- **Linux (x86_64):** [bloodnotes-__VERSION__-linux-x86_64.tar.gz](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-__VERSION__-linux-x86_64.tar.gz) — extract and run `./bloodnotes-linux-x86_64` (contains the binary and `libpdfium.so`)
- **Older versions / release notes:** [github.com/paperbenni-bot/bloodnotes/releases](https://github.com/paperbenni-bot/bloodnotes/releases) — every release keeps its versioned files, so downloads no longer collide in your Downloads folder.
- **Latest release:** [github.com/paperbenni-bot/bloodnotes/releases](https://github.com/paperbenni-bot/bloodnotes/releases)
- **Continuous build of `main`:** [releases/tag/continuous](https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous)

## Status

v__VERSION__ fixes the high-zoom ink issues and the long-pan PDF margin gap:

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
multiply in-app (PDF export uses Multiply), tessellation is CPU-side into one GPU batch, tiles
are cached per open page, and during a pinch-zoom-out old ink tiles can show un-cached margins
until settle (PDFs show the full low-res sheet underneath). Next: PDF text search, share sheet,
lasso, text boxes, notebook rename/delete — see the [guide](/guide).

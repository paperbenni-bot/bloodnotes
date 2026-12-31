# Guide

## Using Bloodnotes

1. **Pick a notes folder.** On Android the first screen asks for a folder using the system
   document picker. Choose a folder in shared storage — for Syncthing, use your synced folder.
   Linux defaults to `~/Bloodnotes` (override with `--folder DIR`).
2. **Create a notebook.** Tap **+**, choose Blank, Ruled, Grid or Dots. A notebook opens with one
   page and is saved as `<slug>-<id>.bnote` on the first stroke or page change.
3. **Write.** Pen and highlighter have their own palettes and three sizes. The eraser removes
   whole strokes. Undo/redo keeps 40 steps per page. The top pills change pages/add a page and
   zoom (tap the percentage to fit). Drag with a finger on Android, or a mouse on desktop, to pan
   when zoomed; with a stylus, drag on paper to write.
4. **Annotate a PDF.** Tap the PDF button in the library (Android opens the document picker;
   Linux uses zenity or `--import-pdf file.pdf`), or simply drop a `.pdf` into the notes folder.
   A PDF-backed notebook appears with one page per PDF page; write with the same tools. The page
   is rendered from the original vector PDF for the current zoom/pan and ink stays vector on top.
   Tap the share icon in the toolbar to export `<name>-annotated.pdf` into the same folder: the
   original text and links are kept and every stroke is added as real PDF paths.
5. **Sync.** On Linux point `--folder` (or `~/Bloodnotes` through a symlink) at the same
   Syncthing folder you picked on Android. Opening the library on Android reloads the folder from
   disk, so changes synced from your desktop appear there.

## File format

`.bnote` is pretty ordinary JSON: `id`, `title`, `template` (0 blank, 1 ruled, 2 grid, 3 dots),
`pages` → `strokes` → `points` (`x`, `y` on a 595×842 pt page, `p` pressure 0–1), plus `tool`
(0 pen, 1 highlighter, 2 eraser isn't stored), `color` (0xRRGGBB), `size` (points). A PDF-backed
notebook also stores `pdf` (the PDF file name in the same folder) and `pdf_pages`, and its ink
uses the same 595×842 page space mapped onto each PDF page. One file per notebook makes sync
and recovery simple: copy the folder and your notes are backed up. `*-annotated.pdf` files are
exports and are never turned into notebooks.

## Agent control (Linux)

```sh
./bloodnotes-linux --demo editor --headless-render editor.png --frames 2

./bloodnotes-linux --folder /tmp/notes --exec "new ruled; title Field notes; tool pen;
  color 1; stroke 0.2,0.3,0.6 0.35,0.4,0.8 0.5,0.35,0.5" --save --dump

./bloodnotes-linux --folder /tmp/notes --import-pdf examples/lecture.pdf \
  --exec "open 0; tool pen; stroke 0.1,0.1,0.5 0.2,0.15,0.8" --save --export-pdf \
  --headless-render pdf.png --frames 2
```

Commands: `demo <name>`, `home`, `templates`, `new <blank|ruled|grid|dots>`, `open <index>`,
`title <text>`, `page <n>`, `prev-page`, `next-page`, `add-page`,
`tool <pen|highlighter|eraser>`, `color <i>`, `size <i>`, `zoom <f>`, `pan <x> <y>`, `undo`,
`redo`, `stroke x,y,p ...` (normalized page coordinates), `erase x,y`. `--save` persists the
changed notebook, `--export-pdf` writes the annotated PDF into the folder, `--import-pdf FILE`
copies a PDF into the folder, and `--dump` prints the document JSON without opening a window.

## Roadmap

- **v0.3** — PDF text search with jump-to-page; share sheet on Android; lasso; text boxes;
  rename/delete notebooks; partial-stroke eraser; PDF outlines.
- **Later** — images, handwriting OCR, shapes, tape, audio, optional infinite canvas.

## Building

```sh
blood pkg fetch && blood check && blood test
./scripts/build-linux.sh                                      # build/bloodnotes-linux + libpdfium.so
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # build/bloodnotes.apk
```

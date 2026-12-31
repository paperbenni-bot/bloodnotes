# Bloodnotes

Handwritten notes that live in **plain files you own**, for Android and Linux, written in
[Blood](https://github.com/anomalyco/blood) (0.0.28).

Every notebook is one `<slug>-<id>.bnote` JSON file inside a folder you pick. On Android the
folder is chosen with the system document picker (storage access framework); on Linux it is a
normal directory (default `~/Bloodnotes`). Point both at a Syncthing folder and your notes sync
between tablet and desktop without an account or a cloud. Ink is stored as vector strokes, so it
stays sharp at every zoom level.

**Download:** [Android APK](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes.apk)
· [Linux x86_64 binary](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-linux-x86_64)
· [Releases](https://github.com/paperbenni-bot/bloodnotes/releases)
· [Continuous build from `main`](https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous)
· [Website](https://paperbenni-bot.github.io/bloodnotes/)

> **Status: v0.1.0 — first playable prototype.** The ink canvas, folder storage, updater,
> Android APK and Linux build work and are covered by 15 pure-Blood host tests. PDF import and
> vector export, share/open-with and lasso are the next milestone (see Roadmap). The Android UI
> has been compiled and packaged in CI but not yet exercised on a phone by the author; test it
> on your own tablet and report what breaks.

## Screenshots

<p align="center">
  <img src="screenshots/home.png" width="30%" alt="Library screen with three sample notebooks, version link and update check">
  &nbsp;
  <img src="screenshots/editor.png" width="30%" alt="Editor: ruled page with ink and highlighter, color and size options, pen/highlighter/eraser toolbar">
  &nbsp;
  <img src="screenshots/zoom.png" width="30%" alt="Zoomed page with vector ink staying sharp">
</p>
<p align="center">
  <img src="screenshots/templates.png" width="23%" alt="Template picker: Blank, Ruled, Grid, Dots">
  &nbsp;
  <img src="screenshots/folder.png" width="23%" alt="First-run folder chooser explaining plain .bnote files and Syncthing">
  &nbsp;
  <img src="screenshots/highlight.png" width="23%" alt="Highlighter selected with its own palette and sizes">
</p>

These are offscreen renders from the Linux build of the same `bn.draw`/`bn.on` UI that ships in
the APK (`--demo <state> --headless-render out.png --frames 2`).

## What works in v0.1.0

- **Library and notebooks.** Grid of notebook covers, page and notebook counts, empty library
  state, template picker with Blank / Ruled / Grid / Dots, add pages, page navigation.
- **Vector ink.** Pen and highlighter strokes store sampled points with pressure; eraser removes
  whole strokes; 40-step undo/redo per page; zoom (50–400%), pan (drag with a finger on Android,
  mouse drag on desktop), fit reset. Ink stays crisp at every zoom because strokes are redrawn
  from points each frame.
- **Stylus support.** On Android the patched host forwards `MotionEvent` pressure and tool type:
  pressure changes pen width, the stylus eraser button erases, finger drags pan instead of
  drawing, and a stylus landing while a finger/palm is down cancels the finger stroke. Palm
  touches reported as `TOOL_TYPE_PALM` are ignored. Desktop uses a constant 0.55 pressure.
- **Plain-file storage and Syncthing.** One JSON `.bnote` file per notebook in the chosen
  folder. Android writes through the persisted SAF tree permission; Linux writes atomically with
  `write_atomic`. Opening the app on the library screen reloads the folder, so edits synced from
  another device appear immediately.
- **Updater.** Same flow as the Set game: GitHub latest release → background download → banner
  with Install; Android uses PackageInstaller, Linux replaces the binary and restarts.
- **Cross-platform + agent control.** Identical UI on Android and Linux. The Linux binary can
  run headless scripts and render PNGs without a display (lavapipe/Vulkan), so agents can drive
  state and inspect screenshots.

## Notes folder and Syncthing

- Android: first launch shows **Choose a notes folder**. Pick a folder in shared storage (for
  example one Syncthing manages). The app keeps read/write permission across restarts.
  `Change` in the library footer opens the picker again; returning home reloads the folder.
- Linux: `~/Bloodnotes` by default, or `--folder DIR`.
- File names are readable slugs plus the notebook id (`lecture-notes-1.bnote`). The file contains
  the title, template, pages, strokes and samples as JSON. A `.bnote` file copied twice is
  repaired on load (the duplicate gets a fresh id).
- Sync semantics are last-writer-wins per file, as with any file sync. Don't edit the same
  notebook on two devices at the same moment; Syncthing conflict copies are kept as separate
  files.

## Agent control (Linux)

```sh
# render a named demo state
./bloodnotes-linux --demo editor --headless-render editor.png --frames 2

# drive state without a window and print the document JSON
./bloodnotes-linux --folder /tmp/notes \
  --exec "new ruled; title Field notes; tool pen; color 1; size 2;
          stroke 0.2,0.3,0.6 0.35,0.4,0.8 0.5,0.35,0.5; undo; redo" \
  --save --dump
```

Commands (`;` or newline separated): `demo <home|editor|highlight|eraser|zoom|page2|grid|dots|templates|empty|folder>`,
`home`, `templates`, `new <blank|ruled|grid|dots>`, `open <index>`, `title <text>`,
`page <n>`, `prev-page`, `next-page`, `add-page`, `tool <pen|highlighter|eraser>`,
`color <i>`, `size <0|1|2>`, `zoom <f>`, `pan <x> <y>`, `undo`, `redo`,
`stroke x,y,p x,y,p ...` (normalized page coordinates + pressure), `erase <x,y>`.
`--save` writes the changed notebook to the folder; `--dump` prints the in-memory document JSON.

## Roadmap

- **v0.2:** PDF import into the folder, PDF pages rendered server-side-free from vector tiles,
  ink over PDFs, export with ink preserved as vectors; share/open-with; lasso selection; text
  boxes; notebook rename/delete; partial-stroke eraser.
- **Later:** images, bookmarks/outlines in the library, OCR/handwriting search, shapes, tape,
  audio, optional infinite canvas. (The original brief also lists outlines; PDF outlines need
  the PDF milestone.)

## How it is built

```
core/                 bncore — pure Blood model, ink state machine, geometry, UI, demos, agent
  model.blood         Page/Stroke/Notebook/Doc, templates, .bnote JSON, folder-library helpers
  state.blood         State, Msg, versions, runtime flags
  update.blood        on(State, Msg, Cmds): drawing, erasing, undo/redo, pages, zoom/pan
  layout.blood        fit/zoom/pan geometry and pressure→width
  theme.blood         light paper-first colours and ink alphas
  draw.blood          all screens: library, templates, editor, canvas batches, toolbar
  demo.blood          seeded sample notes and named demo states
  agent.blood         text command language over the same state
  icons.blood, icon_masks.blood   Lucide masks baked at build time by tools/icons
  core_tests.blood    15 host tests
app/                  bn_android — NativeActivity cdylib
  main.blood          AndroidApp.h exports, folder save/load via AndroidStorageHost, updater
  android/host/       vendored Blood 0.0.28 C23 host + local patches (HOST_PATCH.md)
  android/java/       UpdateBridge/UpdateReceiver (copied from Set) and StorageBridge/
                      BloodnotesActivity (SAF folder picker + .bnote file read/write)
linux/                bn_linux — desktop window, folder load/save, updater, agent CLI
site/                 VitePress website
tools/icons/          build-time Lucide → base64 alpha masks (pkg/svg)
scripts/              build-apk.sh, build-site.sh, linux-clang (wgpu-native wrapper)
.github/workflows/    CI: test → APK + Linux + site → continuous/tag release → Pages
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
- **Linux side.** `ui.Window.open` + wgpu-native Vulkan; updater worker in `pkg/http` +
  `pkg/tls`; headless renders via `--headless-render`.

## Build from source

Needs Blood 0.0.28 on `PATH` and Clang 19.

```sh
blood pkg fetch
blood check
blood test                                   # 15 tests

# Linux window
BLOOD_CC="$PWD/scripts/linux-clang" blood build bnlinux.main -o build/bloodnotes-linux

# Linux APK-on-phone companion: build the arm64 APK (needs Android SDK 34, build-tools 35,
# NDK r27+, JDK)
ANDROID_HOME=... ANDROID_NDK_HOME=... ./scripts/build-apk.sh   # -> build/bloodnotes.apk

# screenshots (needs Vulkan; lavapipe works headless)
VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json \
  ./build/bloodnotes-linux --demo editor --headless-render editor.png --frames 2
```

Generating icons (only needed when changing the Lucide set):

```sh
blood run gen_icons.main > core/icon_masks.blood
```

## Licence and credits

MIT (see `LICENSE`). Icons are [Lucide](https://lucide.dev) (ISC, `third_party/lucide/LICENSE`),
rasterised at build time. Android text and the C23 host are from Blood (MIT, see
`app/android/BLOOD-LICENSE`). `pkg/ui`, `pkg/motion`, `pkg/image`, `pkg/svg`, `pkg/http`,
`pkg/tls` come from the Blood repository.

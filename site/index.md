---
layout: home
hero:
  name: Bloodnotes
  text: Handwritten notes in plain files
  tagline: A vector-ink notebook for Android and Linux, written in Blood. One .bnote file per notebook in a folder you choose — point Syncthing at it and your tablet and desktop stay in sync with no account and no cloud.
  image:
    src: /logo.svg
    alt: Bloodnotes
  actions:
    - theme: brand
      text: Download Android APK
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes.apk
    - theme: alt
      text: Download Linux binary
      link: https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-linux-x86_64
    - theme: alt
      text: Source on GitHub
      link: https://github.com/paperbenni-bot/bloodnotes
features:
  - title: Ink that stays vector
    details: Pen and highlighter strokes store sampled points with stylus pressure and are redrawn at every zoom, so notes stay crisp from 50% to 400%.
  - title: Your folder, your files
    details: Each notebook is one readable .bnote JSON file in a folder you pick with Android's document picker or pass as --folder on Linux. No database, no lock-in.
  - title: Sync with Syncthing
    details: Use a synced folder and edits made on either device show up on the other. Last writer wins per file; conflict copies stay separate files.
  - title: Stylus-first
    details: Pressure-sensitive pen width, stylus eraser button, finger-to-pan, and stylus-priority palm handling on Android. Mouse and trackpad work on desktop.
  - title: A real notebook
    details: Blank, ruled, grid and dot templates, multiple pages, whole-stroke eraser, 40-step undo/redo, zoom and pan, and an in-app updater copied from the Set game.
  - title: Built in Blood, agent-friendly
    details: Model, ink state machine, screens, updater UI and a text command language are pure Blood. The Linux build renders states headlessly to PNG for agents and tests.
---

## Screenshots

<div style="display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:18px;margin-top:18px">
  <figure style="margin:0"><img src="/screenshots/home.png" alt="Library" style="border-radius:18px"><figcaption>Library — three seeded notebooks</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/editor.png" alt="Editor" style="border-radius:18px"><figcaption>Editor — pressure ink, highlighter, options pill, toolbar</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/zoom.png" alt="Zoomed ink" style="border-radius:18px"><figcaption>160% zoom — strokes stay sharp</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/templates.png" alt="Templates" style="border-radius:18px"><figcaption>Template picker</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/highlight.png" alt="Highlighter" style="border-radius:18px"><figcaption>Highlighter palette</figcaption></figure>
  <figure style="margin:0"><img src="/screenshots/folder.png" alt="Folder chooser" style="border-radius:18px"><figcaption>First-run folder chooser for Syncthing users</figcaption></figure>
</div>

## Download

- **Android (arm64-v8a, Android 9+):** [bloodnotes.apk](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes.apk)
- **Linux (x86_64):** [bloodnotes-linux-x86_64](https://github.com/paperbenni-bot/bloodnotes/releases/latest/download/bloodnotes-linux-x86_64)
- **Latest release:** [github.com/paperbenni-bot/bloodnotes/releases](https://github.com/paperbenni-bot/bloodnotes/releases)
- **Continuous build of `main`:** [releases/tag/continuous](https://github.com/paperbenni-bot/bloodnotes/releases/tag/continuous)

## Status

v0.1.0 is the first playable prototype: ink canvas, templates, folder storage, Syncthing sync,
updater, Android APK and Linux build. PDF import and vector export, share/open-with and lasso
come next — see the [guide](/guide) for the full roadmap and agent commands.

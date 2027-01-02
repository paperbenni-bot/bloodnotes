# Local patches to the vendored Android host

The C23 host under `app/android/host/` (and `app/android/AndroidApp.h`, `app/ui_host_abi*.h`,
`app/mac/ui_types.h`, `app/ui_icons.h`) is vendored from Blood `pkg/ui` at tag `v0.0.30`
(MIT, see `BLOOD-LICENSE`). Everything below is the delta over upstream. Re-apply it when
updating the vendored host.

The app builds the NativeActivity host without `BLOOD_ANDROID_VIEW`, so the BloodView-only
files are not vendored.

## `host/native_activity.c`

1. **Safe-area insets (events 200 / 203), system bars and display metrics (event 205).**
   - `blood_android_read_insets_px()` merges the legacy `getSystemWindowInset*`, the API 30+
     `WindowInsets.getInsets(systemBars() | displayCutout())` call and `getDisplayCutout()`, so
     insets are correct under Android 15+ edge-to-edge enforcement.
   - `blood_android_apply_system_bars()` (called on configure) makes the status and navigation
     bars transparent, requests dark status/navigation icons (`APPEARANCE_LIGHT_STATUS_BARS |
     APPEARANCE_LIGHT_NAVIGATION_BARS`, legacy `setSystemUiVisibility` fallback) and puts the
     window in edge-to-edge mode (`setDecorFitsSystemWindows(false)`).
   - `blood_android_dispatch_insets()` sends `a = top`, `b = bottom` (1/16 dp), plus left/right
     as event 203. Configure also dispatches event 205 with `a = display density * 1000` so PDF
     views render at exact physical-pixel resolution (`State.display_scale`).
2. **Auto-updater bridge (event 201).**
   - Same design as the Set game: exported C functions back the `AndroidUpdateHost` Blood
     extern service and call `io.github.paperbennibot.bloodnotes.UpdateBridge`; results arrive
     as event 201 (`a` = stage, text = release tag). The JNI wrapper
     `Java_io_github_paperbennibot_bloodnotes_UpdateBridge_nativeStatus` is exported through
     `@export` in `app/main.blood`.
3. **Internal notes store (kept as a fallback / legacy path).**
   - `blood_android_store_load/save` now use `notes.json` and a 16 MiB cap instead of
     `profile.json`/64 KiB. The app no longer uses this for persistence (it uses the shared
     storage folder below), but the symbols stay wired.
4. **Stylus pressure + tool type (event 204, local) and coalesced history.**
   - `blood_android_dispatch_pointer_sample()` reads `AMotionEvent_getPressure` (fixed 1/4096
     into `a`) and `AMotionEvent_getToolType` (into `mods`) and dispatches event 204 before the
     active pointer's DOWN/MOVE. `app/main.blood` stores it via `bn.set_pointer_sample`.
   - During raw-captured drawing (`grabbed && !sliding`), `ACTION_MOVE` first walks
     `AMotionEvent_getHistorySize`: every historical sample's X/Y (1/16 dp), pressure (event 204)
     and event time is dispatched in time order before the current sample, so batched
     high-frequency stylus input is not lost.
   - Pressure drives pen width; `TOOL_TYPE_ERASER` (4) erases instead of drawing;
     `TOOL_TYPE_FINGER` (1) is dispatched to the editor, which maps it to pan or draw
     according to the bottom-bar finger mode (default: pan). `TOOL_TYPE_STYLUS` (2) is kept
     distinct from mouse/finger so the app reveals its stylus draw/scroll toggle only after a
     real stylus is seen; stylus hover moves also dispatch the sample.
5. **Raw pointer capture for the editor (`REQ_DRAGGING` repurposed, local).**
   - The editor's Blood event handler returns `BLOOD_ANDROID_REQ_DRAGGING` (bit 16) on
     `EV_DOWN`. Our patched `blood_android_track_touch` treats `grabbed` as raw pointer
     capture: every move is dispatched as `EV_MOVE` and the touch is never converted into a
     slop `EV_BLUR` + `EV_SCROLL` (upstream scroll-list behavior) and `EV_UP` always follows.
     This is what makes stylus drawing and single-finger panning work; home/templates do not
     set the bit, so their scroll lists behave normally.
6. **Two-finger pan/zoom/end (events 206 / 207 / 208, local).**
   - When a second finger joins a finger touch, the single-pointer gesture is cancelled
     (`EV_BLUR`) and `pinch_active` tracks the two finger pointer ids. Moves dispatch zoom ratio
     first (event 207, 4096 = 1.0) then centroid delta (event 206, 1/16 dp). Ending either pinch
     pointer or cancelling clears the gesture and dispatches event 208 (`EV_GESTURE_END`);
     remaining fingers are ignored until lifted. A stylus arriving during a pinch wins and
     cancels the pinch (also ending with event 208).
7. **Stylus-priority palm handling (local).**
   - `ACTION_POINTER_DOWN`: a stylus/eraser pointer arriving while a finger or palm owns the
     gesture blurs the finger (`EV_BLUR`, so the app cancels its pan) and starts the gesture
     from the stylus pointer; a finger never steals an active stylus gesture.
   - `ACTION_DOWN` of `AMOTION_EVENT_TOOL_TYPE_PALM` is dropped entirely.
   - When a stylus is active the single-active-pointer logic already ignores other pointers;
     `ACTION_POINTER_UP` of a non-active pointer returns 0.
8. **Notes folder bridge (Java `StorageBridge`).**
   - Exported C functions `blood_android_storage_has_folder`, `blood_android_storage_pick`,
     `blood_android_storage_pick_pdf`, `blood_android_storage_list`,
     `blood_android_storage_read`, `blood_android_storage_write`,
     `blood_android_storage_export_pdf` and
     `blood_android_storage_delete` call `io.github.paperbennibot.bloodnotes.StorageBridge`
     over JNI. `list` returns a small UTF-8 JSON array of names (`{"file"}` for `.bnote`
     archives, `{"file","pdf":true}` for `.pdf`); `read` returns any `.bnote`/`.pdf`/`.json`
     document's bytes (the v2 archive is parsed in Blood); `write` creates or replaces one
     `.bnote`, `.pdf` or `.json` document in the persisted SAF tree; `delete` removes a
     `.bnote` when the user deletes a note from the library. `pick_pdf` opens
     `ACTION_OPEN_DOCUMENT` for one PDF and copies it into the folder; `export_pdf` opens
     `ACTION_CREATE_DOCUMENT` (request 4109) so the user chooses where the annotated PDF is
     saved, then reports success/failure with a Toast in `onActivityResult`.
     `StorageBridge.readNote` caches the bytes from the size-probe call and releases them on the
     immediately following copy call, so large files are read from SAF once per open.
   - No Java→C callback is needed: Blood calls `pick_folder`/`pick_pdf`, and the app re-reads
     the folder when Android delivers `EV_FOCUS` after the picker returns.
   - The APK packages `libpdfium.so` next to `libbloodnotes.so`; `bnpdf` loads it through the
     normal dynamic linker (`FPDF_LoadMemDocument` works from the bytes StorageBridge returns).
9. Host C string package names were updated from `io.github.paperbennibot.set` to
   `io.github.paperbennibot.bloodnotes`. The vendored IME bridge is wired to the library search
   and rename text fields.
10. **Immersive fullscreen while editor chrome is hidden.** `blood_android_set_immersive(handle, on)`
    hides/shows both system bars through `WindowInsetsController` on API 30+ (transient-swipe
    behavior) with legacy immersive-sticky flags before that, then dispatches fresh safe-area
    insets. The configure/focus paths reapply it after rotation or resume. `blood_ui_toggle_fullscreen`
    maps to the same helper.
11. **App-private thumbnail cache.** `blood_android_cache_read/write/delete` store the shared
    `.bt` thumbnail files under `<internalDataPath>/thumbs/`; no storage permission is needed
    and the files never sync with the notes folder.
12. `host/image_store.h`: the activity's upload budget is 128 MiB (was 16 MiB upstream, 64 MiB
    in earlier Bloodnotes builds) so a physical-resolution PDF viewport texture, continuous-page
    PDF thumbnails and ink previews, and the visible grid of dry-ink tiles (256×256 RGBA, plus
    temporary 128×128 pan previews) all fit on high-density tablets without rejected uploads.

## Java shims (`app/android/java/io/github/paperbennibot/bloodnotes/`)

- `UpdateBridge.java`, `UpdateReceiver.java`: copied from Set and pointed at
  `paperbenni-bot/bloodnotes` + `bloodnotes.apk`; background check, APK download and
  `PackageInstaller` install, plus `openUrl`.
- `StorageBridge.java`: `ACTION_OPEN_DOCUMENT_TREE` picker with persisted read/write permission,
  `ACTION_OPEN_DOCUMENT` PDF import (copied into the folder), `DocumentsContract`
  listing/reading/writing of `.bnote`, `.pdf` and `library.json` metadata, and document
  deletion when a note is removed (no AndroidX dependency).
- `BloodnotesActivity.java`: a 20-line `NativeActivity` subclass that calls
  `StorageBridge.attach(this)` in `onCreate` and forwards `onActivityResult`.

Upstream Blood issues behind these shims are the same as for Set: #5895 (generated Android
component classes), #12319 (first-party OS services / pickers), #12097 (end-to-end Android
example), #5894 (host vendoring), #5893 (no android FFI link section).

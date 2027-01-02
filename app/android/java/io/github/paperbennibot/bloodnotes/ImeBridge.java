package io.github.paperbennibot.bloodnotes;

import android.app.Activity;
import android.content.Context;
import android.text.Editable;
import android.text.InputFilter;
import android.text.InputType;
import android.text.TextWatcher;
import android.view.View;
import android.view.ViewGroup;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.widget.EditText;
import android.widget.FrameLayout;

import java.nio.charset.StandardCharsets;

/*
 * Pilot exception (hand-written Java host shim, allowed for now).
 * Upstream work that would let us delete this file or replace it with Blood code:
 *   - anomalyco/blood#10579: NativeActivity fields lack InputConnection/text editing
 *     (paste, selection, IME composition); related: #8428 (surrounding-text IME),
 *     #10704 (non-US hardware keyboards).
 *   - Or migrate to Blood's BloodView + ui.android.Editor host: #12097 (end-to-end
 *     example), #5894 (link ui.android host without copying C sources), #5893 (Android
 *     Ffi test support).
 * Adapted from blood-set's ImeBridge with general text-field input (200 chars) for
 * Bloodnotes' search and dialog fields.
 */
/**
 * NativeActivity has no InputConnection, so the system keyboard cannot type into it
 * directly. This bridge attaches a tiny hidden EditText to the activity's decor view,
 * focuses it to open the real IME, and streams full UTF-8 text plus UTF-16 selection
 * changes back to Blood's focused field. Blood still draws and owns the field; this
 * only supplies the Android editor connection (composition, cursor gestures, selection).
 */
public final class ImeBridge {
    private static EditText editor;
    private static boolean multiline = false;
    private static boolean seeding = false;
    private static boolean syncing = false;
    private static int nativeDepth = 0;
    private static boolean emitPosted = false;
    private static String lastText = "";
    private static int lastStart = 0;
    private static int lastEnd = 0;

    private ImeBridge() {
    }

    private static native void nativeEdit(byte[] utf8, int start, int end);

    static {
        try {
            System.loadLibrary("bloodnotes");
        } catch (Throwable ignored) {
        }
    }

    private static final class BridgeEditText extends EditText {
        BridgeEditText(Context context) {
            super(context);
        }

        @Override
        protected void onSelectionChanged(int selStart, int selEnd) {
            super.onSelectionChanged(selStart, selEnd);
            emit();
        }
    }

    private static void remember() {
        if (editor == null) return;
        lastText = editor.getText().toString();
        lastStart = Math.max(0, editor.getSelectionStart());
        lastEnd = Math.max(0, editor.getSelectionEnd());
    }

    private static void postEmit() {
        if (editor == null || emitPosted) return;
        emitPosted = true;
        boolean posted = editor.post(new Runnable() {
            @Override
            public void run() {
                emitPosted = false;
                emit();
            }
        });
        if (!posted) emitPosted = false;
    }

    private static void emit() {
        if (editor == null || seeding || syncing) return;
        if (nativeDepth > 0) {
            // Never call nativeEdit re-entrantly while native is inside show/select/
            // hide/resume (the host is mid-dispatch and would drop the event). Deliver
            // the snapshot on the next main-loop turn instead.
            postEmit();
            return;
        }
        try {
            String text = editor.getText().toString();
            int len = text.length();
            int start = editor.getSelectionStart();
            int end = editor.getSelectionEnd();
            if (start < 0 || start > len) start = len;
            if (end < 0 || end > len) end = len;
            if (text.equals(lastText) && start == lastStart && end == lastEnd) return;
            lastText = text;
            lastStart = start;
            lastEnd = end;
            nativeEdit(text.getBytes(StandardCharsets.UTF_8), start, end);
        } catch (Throwable ignored) {
        }
    }

    private static void configureEditor(boolean wantMultiline, boolean wantNumber) {
        if (editor == null) return;
        multiline = wantMultiline;
        if (wantNumber) {
            editor.setSingleLine(true);
            editor.setFilters(new InputFilter[] { new InputFilter.LengthFilter(6) });
            editor.setInputType(InputType.TYPE_CLASS_NUMBER);
            editor.setImeOptions(EditorInfo.IME_ACTION_GO
                    | EditorInfo.IME_FLAG_NO_EXTRACT_UI
                    | EditorInfo.IME_FLAG_NO_FULLSCREEN);
            editor.setMinLines(1);
            editor.setMaxLines(1);
        } else if (wantMultiline) {
            editor.setSingleLine(false);
            editor.setHorizontallyScrolling(false);
            editor.setFilters(new InputFilter[] { new InputFilter.LengthFilter(8192) });
            editor.setInputType(InputType.TYPE_CLASS_TEXT
                    | InputType.TYPE_TEXT_FLAG_MULTI_LINE
                    | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
                    | InputType.TYPE_TEXT_FLAG_CAP_SENTENCES);
            editor.setImeOptions(EditorInfo.IME_ACTION_NONE
                    | EditorInfo.IME_FLAG_NO_EXTRACT_UI
                    | EditorInfo.IME_FLAG_NO_FULLSCREEN);
            editor.setMinLines(1);
            editor.setMaxLines(8);
        } else {
            editor.setSingleLine(true);
            editor.setFilters(new InputFilter[] { new InputFilter.LengthFilter(200) });
            editor.setInputType(InputType.TYPE_CLASS_TEXT
                    | InputType.TYPE_TEXT_VARIATION_NORMAL
                    | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
                    | InputType.TYPE_TEXT_FLAG_CAP_SENTENCES);
            editor.setImeOptions(EditorInfo.IME_ACTION_DONE
                    | EditorInfo.IME_FLAG_NO_EXTRACT_UI
                    | EditorInfo.IME_FLAG_NO_FULLSCREEN);
            editor.setMinLines(1);
            editor.setMaxLines(1);
        }
    }

    private static void ensureEditor(Context context) {
        if (editor != null) {
            return;
        }
        BridgeEditText edit = new BridgeEditText(context);
        edit.setSingleLine(true);
        edit.setFilters(new InputFilter[] { new InputFilter.LengthFilter(200) });
        edit.setInputType(InputType.TYPE_CLASS_TEXT
                | InputType.TYPE_TEXT_VARIATION_NORMAL
                | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS
                | InputType.TYPE_TEXT_FLAG_CAP_SENTENCES);
        edit.setImeOptions(EditorInfo.IME_ACTION_DONE
                | EditorInfo.IME_FLAG_NO_EXTRACT_UI
                | EditorInfo.IME_FLAG_NO_FULLSCREEN);
        edit.setAlpha(0.01f);
        edit.setBackground(null);
        edit.setCursorVisible(false);
        edit.setFocusable(true);
        edit.setFocusableInTouchMode(true);
        edit.setImportantForAutofill(View.IMPORTANT_FOR_AUTOFILL_NO);
        edit.addTextChangedListener(new TextWatcher() {
            @Override
            public void beforeTextChanged(CharSequence s, int start, int count, int after) {
            }

            @Override
            public void onTextChanged(CharSequence s, int start, int before, int count) {
            }

            @Override
            public void afterTextChanged(Editable s) {
                emit();
            }
        });
        editor = edit;
    }

    /** Start a new single-line focus session: seed the hidden editor with Blood's UTF-8 text. */
    public static void show(Context context, byte[] initialBytes) {
        showMode(context, initialBytes, false, false);
    }

    /** Start a multiline editor focus session (inline page text boxes). */
    public static void showMultiline(Context context, byte[] initialBytes) {
        showMode(context, initialBytes, true, false);
    }

    /** Start a numeric-keyboard session (page number jump dialog). */
    public static void showNumber(Context context, byte[] initialBytes) {
        showMode(context, initialBytes, false, true);
    }

    private static void showMode(Context context, byte[] initialBytes, boolean wantMultiline, boolean wantNumber) {
        if (!(context instanceof Activity)) {
            return;
        }
        nativeDepth++;
        try {
            ensureEditor(context);
            configureEditor(wantMultiline, wantNumber);
            Activity activity = (Activity) context;
            ViewGroup root = (ViewGroup) activity.getWindow().getDecorView();
            if (editor.getParent() == null) {
                editor.setLayoutParams(new FrameLayout.LayoutParams(1, 1));
                root.addView(editor);
            }
            String text = initialBytes == null
                    ? ""
                    : new String(initialBytes, StandardCharsets.UTF_8);
            seeding = true;
            try {
                if (!text.contentEquals(editor.getText())) {
                    editor.setText(text);
                }
                // A fresh focus starts at the end; Blood pushes the tapped caret on the
                // next frame when it differs.
                editor.setSelection(editor.getText().length());
            } finally {
                seeding = false;
            }
            remember();
            editor.setVisibility(View.VISIBLE);
            editor.requestFocus();
            InputMethodManager imm =
                    (InputMethodManager) activity.getSystemService(Context.INPUT_METHOD_SERVICE);
            if (imm != null) {
                imm.restartInput(editor);
                imm.showSoftInput(editor, InputMethodManager.SHOW_IMPLICIT);
            }
        } catch (Throwable ignored) {
        } finally {
            nativeDepth--;
        }
    }

    /** Re-open the keyboard for the still-focused field without reseeding or restarting it. */
    public static void resume(Context context) {
        if (!(context instanceof Activity) || editor == null) {
            return;
        }
        nativeDepth++;
        try {
            Activity activity = (Activity) context;
            if (editor.getVisibility() != View.VISIBLE) {
                editor.setVisibility(View.VISIBLE);
            }
            if (!editor.isFocused()) {
                editor.requestFocus();
            }
            InputMethodManager imm =
                    (InputMethodManager) activity.getSystemService(Context.INPUT_METHOD_SERVICE);
            if (imm != null) {
                imm.showSoftInput(editor, InputMethodManager.SHOW_IMPLICIT);
            }
        } catch (Throwable ignored) {
        } finally {
            nativeDepth--;
        }
    }

    /** Move the hidden editor's selection to match Blood's caret (UTF-16 units). */
    public static void select(Context context, int start, int end) {
        nativeDepth++;
        try {
            if (editor == null) return;
            String before = editor.getText().toString();
            int len = before.length();
            int s = Math.max(0, Math.min(start, len));
            int e = Math.max(0, Math.min(end, len));
            if (editor.getSelectionStart() == s && editor.getSelectionEnd() == e) return;
            syncing = true;
            try {
                editor.setSelection(s, e);
            } finally {
                syncing = false;
            }
            if (!editor.getText().toString().equals(before)) {
                // The IME changed the text while we moved the caret: let a deferred
                // emit deliver the real snapshot instead of caching it as synced.
                postEmit();
            } else {
                remember();
            }
        } catch (Throwable ignored) {
        } finally {
            nativeDepth--;
        }
    }

    /** Hide the IME and release the hidden editor's focus. */
    public static void hide(Context context) {
        if (!(context instanceof Activity)) {
            return;
        }
        nativeDepth++;
        try {
            Activity activity = (Activity) context;
            InputMethodManager imm =
                    (InputMethodManager) activity.getSystemService(Context.INPUT_METHOD_SERVICE);
            if (imm != null) {
                imm.hideSoftInputFromWindow(
                        activity.getWindow().getDecorView().getWindowToken(), 0);
            }
            if (editor != null) {
                seeding = true;
                try {
                    editor.clearFocus();
                    editor.setVisibility(View.GONE);
                } finally {
                    seeding = false;
                }
            }
        } catch (Throwable ignored) {
        } finally {
            nativeDepth--;
        }
    }
}

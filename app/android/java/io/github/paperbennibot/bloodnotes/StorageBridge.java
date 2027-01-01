package io.github.paperbennibot.bloodnotes;

import android.app.Activity;
import android.content.ContentResolver;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.OpenableColumns;
import android.widget.Toast;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;

/*
 * Notes-folder bridge: the user picks one folder with the system document picker (SAF);
 * Bloodnotes stores every notebook as a plain "<slug>-<id>.bnote" JSON file in it and keeps
 * imported PDFs as ordinary "*.pdf" documents in the same folder. Because the folder is an
 * ordinary shared-storage directory, Syncthing (or any file sync tool) can synchronize it
 * with the desktop build. The tree URI is persisted across launches.
 */
public final class StorageBridge {
    private static final String PREFS = "bloodnotes";
    private static final String KEY_TREE = "tree_uri";
    private static final int REQ_PICK = 4107;
    private static final int REQ_PDF = 4108;
    private static final int REQ_EXPORT = 4109;
    private static final String EXT = ".bnote";
    private static final int MAX_FILES = 512;
    private static final long MAX_FILE = 512L * 1024L * 1024L;
    private static final long MAX_PDF = 256L * 1024L * 1024L;

    private static Activity activity;
    // Two-call read protocol (size probe then copy) served from one file read: the probe
    // caches the bytes and the copy call consumes and releases the cache immediately.
    private static String cachedReadName;
    private static byte[] cachedReadData;
    // Pending annotated-PDF payload while the system create-document picker is open.
    private static byte[] pendingExportData;
    private static String pendingExportName;

    private StorageBridge() {
    }

    static void attach(Activity a) {
        activity = a;
    }

    static void pickFolder(Context ctx) {
        Activity a = activity;
        if (a == null) return;
        try {
            Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
            intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION
                    | Intent.FLAG_GRANT_WRITE_URI_PERMISSION
                    | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION
                    | Intent.FLAG_GRANT_PREFIX_URI_PERMISSION);
            a.startActivityForResult(intent, REQ_PICK);
        } catch (Throwable ignored) {
        }
    }

    /** Opens the system document picker for one PDF; the chosen file is copied into the folder. */
    static void pickPdf(Context ctx) {
        Activity a = activity;
        if (a == null) return;
        try {
            Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
            intent.addCategory(Intent.CATEGORY_OPENABLE);
            intent.setType("application/pdf");
            intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
            a.startActivityForResult(intent, REQ_PDF);
        } catch (Throwable ignored) {
        }
    }

    /** Asks the user where to save an annotated PDF and writes `data` to the chosen document. */
    static boolean exportPdf(Context ctx, String name, byte[] data) {
        Activity a = activity;
        if (a == null || data == null) return false;
        String suggested = (name == null || name.isEmpty()) ? "bloodnotes-export.pdf" : name;
        if (!suggested.toLowerCase(java.util.Locale.ROOT).endsWith(".pdf")) suggested = suggested + ".pdf";
        try {
            pendingExportData = data;
            pendingExportName = suggested;
            Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
            intent.addCategory(Intent.CATEGORY_OPENABLE);
            intent.setType("application/pdf");
            intent.putExtra(Intent.EXTRA_TITLE, suggested);
            intent.addFlags(Intent.FLAG_GRANT_WRITE_URI_PERMISSION | Intent.FLAG_GRANT_READ_URI_PERMISSION);
            a.startActivityForResult(intent, REQ_EXPORT);
            return true;
        } catch (Throwable ignored) {
            pendingExportData = null;
            pendingExportName = null;
            return false;
        }
    }

    private static void finishExport(Activity a, int resultCode, Intent data) {
        byte[] payload = pendingExportData;
        String name = pendingExportName;
        pendingExportData = null;
        pendingExportName = null;
        if (resultCode != Activity.RESULT_OK || data == null || data.getData() == null || payload == null) {
            return;
        }
        OutputStream os = null;
        boolean ok = false;
        try {
            os = a.getContentResolver().openOutputStream(data.getData(), "wt");
            if (os != null) {
                os.write(payload);
                os.flush();
                ok = true;
            }
        } catch (Throwable ignored) {
        } finally {
            if (os != null) {
                try { os.close(); } catch (Throwable ignored) {}
            }
        }
        String msg = ok ? "Exported " + name : "Could not save PDF";
        try { Toast.makeText(a, msg, Toast.LENGTH_SHORT).show(); } catch (Throwable ignored) {}
    }

    static void onActivityResult(int requestCode, int resultCode, Intent data) {
        if (requestCode == REQ_EXPORT) {
            Activity a = activity;
            if (a != null) finishExport(a, resultCode, data);
            else { pendingExportData = null; pendingExportName = null; }
            return;
        }
        if (resultCode != Activity.RESULT_OK || data == null) return;
        Activity a = activity;
        if (a == null) return;
        if (requestCode == REQ_PICK) {
            Uri uri = data.getData();
            if (uri == null) return;
            try {
                a.getContentResolver().takePersistableUriPermission(uri,
                        Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
            } catch (Throwable ignored) {
            }
            a.getSharedPreferences(PREFS, Context.MODE_PRIVATE).edit().putString(KEY_TREE, uri.toString()).apply();
        } else if (requestCode == REQ_PDF) {
            copyPickedPdf(a, data.getData());
        }
    }

    private static Uri treeUri(Context ctx) {
        SharedPreferences p = ctx.getSharedPreferences(PREFS, Context.MODE_PRIVATE);
        String raw = p.getString(KEY_TREE, null);
        if (raw == null || raw.isEmpty()) return null;
        return Uri.parse(raw);
    }

    static boolean hasFolder(Context ctx) {
        return treeUri(ctx) != null;
    }

    private static Uri rootDocument(Uri tree) {
        return DocumentsContract.buildDocumentUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree));
    }

    private static Uri childrenUri(Uri tree) {
        return DocumentsContract.buildChildDocumentsUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree));
    }

    private static byte[] readDocument(ContentResolver cr, Uri uri, long limit) {
        InputStream in = null;
        try {
            in = cr.openInputStream(uri);
            if (in == null) return null;
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] buf = new byte[16384];
            long total = 0L;
            int n;
            while ((n = in.read(buf)) > 0) {
                total += n;
                if (total > limit) return null;
                out.write(buf, 0, n);
            }
            return out.toByteArray();
        } catch (Throwable ignored) {
            return null;
        } finally {
            if (in != null) {
                try {
                    in.close();
                } catch (Throwable ignored) {
                }
            }
        }
    }

    /** JSON array: .bnote files as {"file","content"}, PDFs as {"file","pdf":true}. */
    static byte[] listNotes(Context ctx) {
        JSONArray arr = new JSONArray();
        Uri tree = treeUri(ctx);
        if (tree != null) {
            ContentResolver cr = ctx.getContentResolver();
            Cursor c = null;
            try {
                c = cr.query(childrenUri(tree), new String[]{
                        DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                        DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                        DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null);
                int count = 0;
                while (c != null && c.moveToNext() && count < MAX_FILES) {
                    String id = c.getString(0);
                    String name = c.getString(1);
                    String mime = c.getString(2);
                    if (id == null || name == null || mime == null) continue;
                    if (mime.equals(DocumentsContract.Document.MIME_TYPE_DIR)) continue;
                    boolean bnote = name.endsWith(EXT);
                    boolean pdf = name.toLowerCase(java.util.Locale.ROOT).endsWith(".pdf");
                    if (!bnote && !pdf) continue;
                    JSONObject o = new JSONObject();
                    o.put("file", name);
                    if (!bnote) { o.put("pdf", true); }
                    arr.put(o);
                    count++;
                }
            } catch (Throwable ignored) {
            } finally {
                if (c != null) {
                    try {
                        c.close();
                    } catch (Throwable ignored) {
                    }
                }
            }
        }
        return arr.toString().getBytes(StandardCharsets.UTF_8);
    }

    /** Reads any file (a .bnote or .pdf) from the chosen folder by display name. */
    static byte[] readNote(Context ctx, String name) {
        if (cachedReadData != null && name != null && name.equals(cachedReadName)) {
            byte[] d = cachedReadData;
            cachedReadData = null;
            cachedReadName = null;
            return d;
        }
        cachedReadData = null;
        cachedReadName = null;
        Uri tree = treeUri(ctx);
        if (tree == null || name == null) return null;
        ContentResolver cr = ctx.getContentResolver();
        Cursor c = null;
        try {
            c = cr.query(childrenUri(tree), new String[]{
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null);
            while (c != null && c.moveToNext()) {
                String id = c.getString(0);
                String nm = c.getString(1);
                String mime = c.getString(2);
                if (id == null || nm == null || mime == null) continue;
                if (mime.equals(DocumentsContract.Document.MIME_TYPE_DIR)) continue;
                if (name.equals(nm)) {
                    long limit = name.toLowerCase(java.util.Locale.ROOT).endsWith(".pdf") ? MAX_PDF : MAX_FILE;
                    byte[] data = readDocument(cr, DocumentsContract.buildDocumentUriUsingTree(tree, id), limit);
                    if (data != null && data.length > 0) {
                        cachedReadName = name;
                        cachedReadData = data;
                    }
                    return data;
                }
            }
        } catch (Throwable ignored) {
        } finally {
            if (c != null) {
                try {
                    c.close();
                } catch (Throwable ignored) {
                }
            }
        }
        return null;
    }

    /** Creates or replaces `<name>` (.bnote or .pdf) in the chosen folder. */
    static boolean writeNote(Context ctx, String name, byte[] data) {
        if (name != null && name.equals(cachedReadName)) {
            cachedReadData = null;
            cachedReadName = null;
        }
        Uri tree = treeUri(ctx);
        if (tree == null || name == null || data == null) return false;
        if (name.isEmpty() || name.contains("/") || name.contains("\\")) return false;
        boolean bnote = name.endsWith(EXT);
        boolean pdf = name.toLowerCase(java.util.Locale.ROOT).endsWith(".pdf");
        boolean json = name.endsWith(".json");
        if (!bnote && !pdf && !json) return false;
        ContentResolver cr = ctx.getContentResolver();
        Uri target = null;
        Cursor c = null;
        try {
            c = cr.query(childrenUri(tree), new String[]{
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null);
            while (c != null && c.moveToNext()) {
                String id = c.getString(0);
                String nm = c.getString(1);
                String mime = c.getString(2);
                if (id == null || nm == null || mime == null) continue;
                if (mime.equals(DocumentsContract.Document.MIME_TYPE_DIR)) continue;
                if (name.equals(nm)) {
                    target = DocumentsContract.buildDocumentUriUsingTree(tree, id);
                    break;
                }
            }
        } catch (Throwable ignored) {
        } finally {
            if (c != null) {
                try {
                    c.close();
                } catch (Throwable ignored) {
                }
            }
        }
        OutputStream os = null;
        try {
            if (target == null) {
                String mime = pdf ? "application/pdf" : (json ? "application/json" : "application/octet-stream");
                target = DocumentsContract.createDocument(cr, rootDocument(tree), mime, name);
            }
            if (target == null) return false;
            os = cr.openOutputStream(target, "wt");
            if (os == null) return false;
            os.write(data);
            os.flush();
            return true;
        } catch (Throwable ignored) {
            return false;
        } finally {
            if (os != null) {
                try {
                    os.close();
                } catch (Throwable ignored) {
                }
            }
        }
    }

    /** Deletes `<name>` (.bnote/.json) from the chosen folder. Linked PDFs are left alone. */
    static boolean deleteNote(Context ctx, String name) {
        if (name != null && name.equals(cachedReadName)) {
            cachedReadData = null;
            cachedReadName = null;
        }
        Uri tree = treeUri(ctx);
        if (tree == null || name == null || name.isEmpty()) return false;
        if (name.contains("/") || name.contains("\\")) return false;
        ContentResolver cr = ctx.getContentResolver();
        Cursor c = null;
        try {
            c = cr.query(childrenUri(tree), new String[]{
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null);
            while (c != null && c.moveToNext()) {
                String id = c.getString(0);
                String nm = c.getString(1);
                String mime = c.getString(2);
                if (id == null || nm == null || mime == null) continue;
                if (mime.equals(DocumentsContract.Document.MIME_TYPE_DIR)) continue;
                if (name.equals(nm)) {
                    return DocumentsContract.deleteDocument(cr, DocumentsContract.buildDocumentUriUsingTree(tree, id));
                }
            }
        } catch (Throwable ignored) {
        } finally {
            if (c != null) {
                try {
                    c.close();
                } catch (Throwable ignored) {
                }
            }
        }
        return false;
    }

    private static String displayName(ContentResolver cr, Uri uri) {
        Cursor c = null;
        try {
            c = cr.query(uri, new String[]{OpenableColumns.DISPLAY_NAME}, null, null, null);
            if (c != null && c.moveToFirst()) {
                String name = c.getString(0);
                if (name != null && !name.isEmpty()) return name;
            }
        } catch (Throwable ignored) {
        } finally {
            if (c != null) {
                try {
                    c.close();
                } catch (Throwable ignored) {
                }
            }
        }
        return "imported.pdf";
    }

    private static String uniquePdfName(Context ctx, Uri tree, String raw) {
        String base = raw;
        int slash = Math.max(base.lastIndexOf('/'), base.lastIndexOf('\\'));
        if (slash >= 0) base = base.substring(slash + 1);
        if (!base.toLowerCase(java.util.Locale.ROOT).endsWith(".pdf")) base = base + ".pdf";
        String stem = base.substring(0, base.length() - 4);
        java.util.HashSet<String> names = new java.util.HashSet<>();
        Cursor c = null;
        try {
            c = ctx.getContentResolver().query(childrenUri(tree), new String[]{
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME}, null, null, null);
            while (c != null && c.moveToNext()) {
                String nm = c.getString(0);
                if (nm != null) names.add(nm);
            }
        } catch (Throwable ignored) {
        } finally {
            if (c != null) {
                try {
                    c.close();
                } catch (Throwable ignored) {
                }
            }
        }
        String candidate = base;
        int n = 2;
        while (names.contains(candidate)) {
            candidate = stem + " (" + n + ").pdf";
            n++;
        }
        return candidate;
    }

    /** Copies the PDF chosen in the system picker into the notes folder. */
    private static void copyPickedPdf(Activity a, Uri src) {
        if (src == null) return;
        Uri tree = treeUri(a);
        if (tree == null) return;
        try {
            byte[] data = readDocument(a.getContentResolver(), src, MAX_PDF);
            if (data == null || data.length == 0) return;
            String name = uniquePdfName(a, tree, displayName(a.getContentResolver(), src));
            Uri dst = DocumentsContract.createDocument(a.getContentResolver(), rootDocument(tree),
                    "application/pdf", name);
            if (dst == null) return;
            OutputStream os = a.getContentResolver().openOutputStream(dst, "wt");
            if (os == null) return;
            try {
                os.write(data);
                os.flush();
            } finally {
                os.close();
            }
        } catch (Throwable ignored) {
        }
    }
}

package io.github.paperbennibot.bloodnotes;

import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageInstaller;
import android.net.Uri;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;

import org.json.JSONArray;
import org.json.JSONObject;

/*
 * Pilot exception (hand-written Java host shim, allowed for now).
 * Upstream work that would let us delete this file or replace it with Blood code:
 *   - anomalyco/blood#5895: no generated Android component classes / native-backed
 *     receiver+service Java (our UpdateReceiver is the receiver half).
 *   - anomalyco/blood#12319: first-party OS service bindings; in-app PackageInstaller
 *     updates are not listed there yet.
 *   - anomalyco/blood#5756: precompiled bridge DEX + native APK signing so packaging
 *     does not need a JDK (javac/d8/apksigner).
 * Blood's pkg/http + TLS could replace the GitHub HTTP/download part once the package
 * is wired into the app; PackageInstaller still needs a platform bridge.
 */
/**
 * Small Android host shim for the updater. It checks the GitHub releases API in the
 * background, downloads the signed APK into the app cache and hands it to
 * PackageInstaller. All game/UI code stays in Blood; this class only does the
 * platform network, package-manager and browser-intent work Blood cannot do on Android.
 */
public final class UpdateBridge {
    public static final int STAGE_NONE = 0;
    public static final int STAGE_DOWNLOADING = 1;
    public static final int STAGE_READY = 2;
    public static final int STAGE_FAILED = 3;
    public static final int STAGE_UP_TO_DATE = 5;

    private static final String API =
            "https://api.github.com/repos/paperbenni-bot/bloodnotes/releases/latest";
    private static final String APK_FILE = "update.apk";
    private static final String UPDATE_DIR = "updates";
    private static final long MAX_APK_BYTES = 64L * 1024L * 1024L;

    private static volatile String latestTag = "";

    static {
        try {
            System.loadLibrary("bloodnotes");
        } catch (Throwable ignored) {
        }
    }

    private UpdateBridge() {
    }

    /** Open a URL in the system browser (home-screen version link). */
    public static void openUrl(Context context, byte[] urlBytes) {
        try {
            if (context == null || urlBytes == null) return;
            String url = new String(urlBytes, StandardCharsets.UTF_8);
            if (url.isEmpty()) return;
            Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
            intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            context.getApplicationContext().startActivity(intent);
        } catch (Throwable ignored) {
        }
    }

    private static native void nativeStatus(int stage, String tag);

    /** Called from Java (receiver) or background threads; posts onto the Android main thread. */
    public static void notifyStatus(final int stage, final String tag) {
        try {
            new Handler(Looper.getMainLooper()).post(new Runnable() {
                @Override
                public void run() {
                    try {
                        nativeStatus(stage, tag);
                    } catch (Throwable ignored) {
                    }
                }
            });
        } catch (Throwable ignored) {
        }
    }

    public static void notifyInstallFailed() {
        notifyStatus(STAGE_FAILED, latestTag);
    }

    /** Start the background release check (called once from the Blood app on its first event). */
    public static void check(Context context) {
        startCheck(context, false);
    }

    /** Manual "Check for updates" from the home menu: reports up-to-date or failure too. */
    public static void manualCheck(Context context) {
        startCheck(context, true);
    }

    private static void startCheck(Context context, final boolean manual) {
        final Context app = context.getApplicationContext();
        Thread thread = new Thread(new Runnable() {
            @Override
            public void run() {
                checkInBackground(app, manual);
            }
        }, "bloodnotes-update-check");
        thread.setDaemon(true);
        thread.start();
    }

    /** Install the already-downloaded APK; asks for unknown-sources permission first. */
    public static void install(Context context) {
        final Context app = context.getApplicationContext();
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O
                    && !app.getPackageManager().canRequestPackageInstalls()) {
                Intent settings = new Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES,
                        Uri.parse("package:" + app.getPackageName()));
                settings.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                app.startActivity(settings);
                return;
            }
        } catch (Throwable t) {
            notifyStatus(STAGE_FAILED, latestTag);
            return;
        }
        Thread thread = new Thread(new Runnable() {
            @Override
            public void run() {
                installInBackground(app);
            }
        }, "bloodnotes-update-install");
        thread.setDaemon(true);
        thread.start();
    }

    private static String versionName(Context app) {
        try {
            PackageInfo info = app.getPackageManager().getPackageInfo(app.getPackageName(), 0);
            return info.versionName == null ? "" : info.versionName;
        } catch (Throwable t) {
            return "";
        }
    }

    private static int[] parseVersion(String tag) {
        if (tag == null) {
            return null;
        }
        String s = tag.trim();
        if (s.startsWith("v") || s.startsWith("V")) {
            s = s.substring(1);
        }
        String[] parts = s.split("\\.");
        if (parts.length != 3) {
            return null;
        }
        int[] out = new int[3];
        try {
            for (int i = 0; i < 3; i++) {
                if (parts[i].isEmpty()) {
                    return null;
                }
                out[i] = Integer.parseInt(parts[i]);
                if (out[i] < 0) {
                    return null;
                }
            }
        } catch (NumberFormatException e) {
            return null;
        }
        return out;
    }

    private static boolean isNewer(String latest, String current) {
        int[] a = parseVersion(latest);
        int[] b = parseVersion(current);
        if (a == null || b == null) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            if (a[i] != b[i]) {
                return a[i] > b[i];
            }
        }
        return false;
    }

    private static String readBody(InputStream in, long limit) throws Exception {
        StringBuilder out = new StringBuilder();
        byte[] buf = new byte[8192];
        long total = 0;
        int n;
        while ((n = in.read(buf)) > 0) {
            total += n;
            if (total > limit) {
                throw new java.io.IOException("response too large");
            }
            out.append(new String(buf, 0, n, "UTF-8"));
        }
        return out.toString();
    }

    /** Versioned APK first (`bloodnotes-<version>.apk`), then any versioned APK, then legacy. */
    private static String pickAssetUrl(String tag, JSONArray assets) {
        if (assets == null) return "";
        String version = tag;
        if (version.startsWith("v") || version.startsWith("V")) version = version.substring(1);
        String exact = "bloodnotes-" + version + ".apk";
        String anyVersioned = "";
        String legacy = "";
        for (int i = 0; i < assets.length(); i++) {
            JSONObject asset = assets.optJSONObject(i);
            if (asset == null) continue;
            String name = asset.optString("name", "");
            String url = asset.optString("browser_download_url", "");
            if (url.isEmpty()) continue;
            if (exact.equals(name)) return url;
            if (name.startsWith("bloodnotes-") && name.endsWith(".apk") && anyVersioned.isEmpty()) {
                anyVersioned = url;
            }
            if ("bloodnotes.apk".equals(name) && legacy.isEmpty()) legacy = url;
        }
        return !anyVersioned.isEmpty() ? anyVersioned : legacy;
    }

    private static void checkInBackground(Context app, boolean manual) {
        String tag = "";
        try {
            String current = versionName(app);
            HttpURLConnection conn = (HttpURLConnection) new URL(API).openConnection();
            conn.setConnectTimeout(10000);
            conn.setReadTimeout(15000);
            conn.setInstanceFollowRedirects(true);
            conn.setRequestProperty("Accept", "application/vnd.github+json");
            conn.setRequestProperty("User-Agent", "Bloodnotes");
            if (conn.getResponseCode() != 200) {
                conn.disconnect();
                if (manual) {
                    notifyStatus(STAGE_FAILED, "");
                }
                return;
            }
            String body = readBody(conn.getInputStream(), 512L * 1024L);
            conn.disconnect();
            JSONObject release = new JSONObject(body);
            tag = release.optString("tag_name", "");
            if (!isNewer(tag, current)) {
                if (manual) {
                    notifyStatus(STAGE_UP_TO_DATE, "");
                }
                return;
            }
            latestTag = tag;
            notifyStatus(STAGE_DOWNLOADING, tag);

            String url = pickAssetUrl(tag, release.optJSONArray("assets"));
            if (url.isEmpty()) {
                notifyStatus(STAGE_FAILED, tag);
                return;
            }

            File dir = new File(app.getCacheDir(), UPDATE_DIR);
            if (!dir.isDirectory() && !dir.mkdirs()) {
                notifyStatus(STAGE_FAILED, tag);
                return;
            }
            File tmp = new File(dir, APK_FILE + ".part");
            File dest = new File(dir, APK_FILE);

            HttpURLConnection dl = (HttpURLConnection) new URL(url).openConnection();
            dl.setConnectTimeout(15000);
            dl.setReadTimeout(30000);
            dl.setInstanceFollowRedirects(true);
            dl.setRequestProperty("User-Agent", "Bloodnotes");
            if (dl.getResponseCode() != 200) {
                dl.disconnect();
                notifyStatus(STAGE_FAILED, tag);
                return;
            }
            long total = 0;
            InputStream in = dl.getInputStream();
            OutputStream out = new FileOutputStream(tmp);
            try {
                byte[] buf = new byte[65536];
                int n;
                while ((n = in.read(buf)) > 0) {
                    total += n;
                    if (total > MAX_APK_BYTES) {
                        throw new java.io.IOException("download too large");
                    }
                    out.write(buf, 0, n);
                }
            } finally {
                try {
                    out.close();
                } catch (Throwable ignored) {
                }
                try {
                    in.close();
                } catch (Throwable ignored) {
                }
                dl.disconnect();
            }
            if (total < 4096L) {
                //noinspection ResultOfMethodCallIgnored
                tmp.delete();
                notifyStatus(STAGE_FAILED, tag);
                return;
            }
            if (dest.exists() && !dest.delete()) {
                //noinspection ResultOfMethodCallIgnored
                tmp.delete();
                notifyStatus(STAGE_FAILED, tag);
                return;
            }
            if (!tmp.renameTo(dest)) {
                //noinspection ResultOfMethodCallIgnored
                tmp.delete();
                notifyStatus(STAGE_FAILED, tag);
                return;
            }
            notifyStatus(STAGE_READY, tag);
        } catch (Throwable t) {
            if (!tag.isEmpty()) {
                notifyStatus(STAGE_FAILED, tag);
            } else if (manual) {
                notifyStatus(STAGE_FAILED, "");
            }
        }
    }

    private static void installInBackground(Context app) {
        String tag = latestTag;
        File apk = new File(new File(app.getCacheDir(), UPDATE_DIR), APK_FILE);
        if (!apk.isFile() || apk.length() < 4096L) {
            notifyStatus(STAGE_FAILED, tag);
            return;
        }
        PackageInstaller installer = app.getPackageManager().getPackageInstaller();
        int sessionId = -1;
        boolean committed = false;
        try {
            PackageInstaller.SessionParams params = new PackageInstaller.SessionParams(
                    PackageInstaller.SessionParams.MODE_FULL_INSTALL);
            params.setSize(apk.length());
            sessionId = installer.createSession(params);
            Intent statusIntent = new Intent(app, UpdateReceiver.class);
            statusIntent.setAction(UpdateReceiver.ACTION_STATUS);
            int flags = android.app.PendingIntent.FLAG_UPDATE_CURRENT;
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                flags |= android.app.PendingIntent.FLAG_MUTABLE;
            }
            android.app.PendingIntent pending = android.app.PendingIntent.getBroadcast(
                    app, sessionId, statusIntent, flags);

            PackageInstaller.Session session = installer.openSession(sessionId);
            try {
                InputStream in = new FileInputStream(apk);
                OutputStream out = session.openWrite("base.apk", 0, apk.length());
                try {
                    byte[] buf = new byte[65536];
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        out.write(buf, 0, n);
                    }
                    session.fsync(out);
                } finally {
                    try {
                        out.close();
                    } catch (Throwable ignored) {
                    }
                    try {
                        in.close();
                    } catch (Throwable ignored) {
                    }
                }
                session.commit(pending.getIntentSender());
                committed = true;
            } finally {
                try {
                    session.close();
                } catch (Throwable ignored) {
                }
            }
        } catch (Throwable t) {
            try {
                if (!committed && sessionId != -1) {
                    installer.abandonSession(sessionId);
                }
            } catch (Throwable ignored) {
            }
            notifyStatus(STAGE_FAILED, tag);
        }
    }
}

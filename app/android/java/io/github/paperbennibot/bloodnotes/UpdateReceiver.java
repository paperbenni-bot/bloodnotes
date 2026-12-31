package io.github.paperbennibot.bloodnotes;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInstaller;

/*
 * Pilot exception (hand-written Java host shim, allowed for now).
 * Remove/replace with Blood-generated code when anomalyco/blood#5895 (generated thin
 * Android component classes backed by native exports) and #12319 (first-party OS
 * service bindings, including PackageInstaller) are resolved; #5756 tracks building
 * the APK without a JDK. Android requires a Java BroadcastReceiver class in the
 * manifest, so upstream would need to generate/ship this glue rather than eliminate
 * the class itself.
 */
/** Receives PackageInstaller session status for the auto-updater. */
public class UpdateReceiver extends BroadcastReceiver {
    public static final String ACTION_STATUS = "io.github.paperbennibot.bloodnotes.INSTALL_STATUS";

    @Override
    public void onReceive(Context context, Intent intent) {
        if (intent == null) {
            return;
        }
        int status = intent.getIntExtra(PackageInstaller.EXTRA_STATUS,
                PackageInstaller.STATUS_FAILURE);
        if (status == PackageInstaller.STATUS_PENDING_USER_ACTION) {
            Intent confirm = intent.getParcelableExtra(Intent.EXTRA_INTENT);
            if (confirm != null) {
                confirm.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                try {
                    context.startActivity(confirm);
                } catch (Throwable ignored) {
                }
            }
        } else if (status == PackageInstaller.STATUS_FAILURE
                || status == PackageInstaller.STATUS_FAILURE_ABORTED
                || status == PackageInstaller.STATUS_FAILURE_BLOCKED
                || status == PackageInstaller.STATUS_FAILURE_CONFLICT
                || status == PackageInstaller.STATUS_FAILURE_INCOMPATIBLE
                || status == PackageInstaller.STATUS_FAILURE_INVALID
                || status == PackageInstaller.STATUS_FAILURE_STORAGE) {
            UpdateBridge.notifyInstallFailed();
        }
    }
}

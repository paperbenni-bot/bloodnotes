package io.github.paperbennibot.bloodnotes;

import android.app.NativeActivity;
import android.content.Intent;
import android.os.Bundle;

/** NativeActivity subclass that only forwards the SAF folder-picker result to StorageBridge. */
public class BloodnotesActivity extends NativeActivity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        StorageBridge.attach(this);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        StorageBridge.onActivityResult(requestCode, resultCode, data);
    }
}

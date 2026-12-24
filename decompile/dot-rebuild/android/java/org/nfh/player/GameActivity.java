package org.nfh.player;

import android.app.Activity;
import android.app.AlertDialog;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Path;
import android.os.Bundle;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.widget.FrameLayout;

/** Runs in its own process, which ends with it: no memory of a finished game stays behind. */
public final class GameActivity extends Activity implements GameView.Listener {
    private GameView view;

    @Override protected void onCreate(Bundle saved) {
        super.onCreate(null);
        String data = getIntent().getStringExtra("data"), profile = getIntent().getStringExtra("profile");
        if (data == null || profile == null) { finish(); return; }
        if (android.os.Build.VERSION.SDK_INT >= 28) getWindow().getAttributes().layoutInDisplayCutoutMode =
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        boolean stretch = getIntent().getBooleanExtra("stretch", false);
        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(Color.BLACK);
        view = new GameView(this, data, profile, getIntent().getIntExtra("doubleTapMs", 300), stretch,
                getIntent().getBooleanExtra("hints", true), this);
        root.addView(view, new FrameLayout.LayoutParams(-1, -1, Gravity.CENTER));
        // Wide phones have black bars beside the 4:3 picture: the buttons live there.
        float dp = getResources().getDisplayMetrics().density;
        int side = Math.round(56 * dp), edge = Math.round(12 * dp);
        FrameLayout.LayoutParams left = new FrameLayout.LayoutParams(side, side, Gravity.START | Gravity.TOP);
        left.setMargins(edge, edge, edge, edge);
        root.addView(new Pad(this, GameView.BACK), left);
        FrameLayout.LayoutParams right = new FrameLayout.LayoutParams(side, side, Gravity.END | Gravity.TOP);
        right.setMargins(edge, edge, edge, edge);
        root.addView(new Pad(this, GameView.WOODY), right);
        setContentView(root);
        immersive();
    }

    private final class Pad extends View {
        private final int command;
        private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Path head = new Path();
        Pad(Activity context, int command) {
            super(context);
            this.command = command;
            setContentDescription(getString(command == GameView.BACK ? R.string.pad_pause : R.string.pad_woody));
            setOnClickListener(v -> view.command(command));
        }
        @Override protected void onDraw(Canvas canvas) {
            float w = getWidth(), r = w / 2;
            paint.setStyle(Paint.Style.FILL);
            paint.setColor(isPressed() ? 0xc0ffd21e : 0x60203040);
            canvas.drawCircle(r, r, r, paint);
            paint.setColor(isPressed() ? 0xff202020 : 0xc0ffffff);
            if (command == GameView.BACK) {
                canvas.drawRect(w * .34f, w * .3f, w * .45f, w * .7f, paint);
                canvas.drawRect(w * .55f, w * .3f, w * .66f, w * .7f, paint);
            } else { // Woody: a head with shoulders
                canvas.drawCircle(r, w * .38f, w * .13f, paint);
                head.rewind();
                head.addArc(w * .26f, w * .54f, w * .74f, w * .98f, 180, 180);
                head.close();
                canvas.drawPath(head, paint);
            }
        }
        @Override protected void drawableStateChanged() { super.drawableStateChanged(); invalidate(); }
    }

    @SuppressWarnings("deprecation") private void immersive() {
        getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }
    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) immersive();
    }
    @Override protected void onPause() {
        if (view != null) view.command(GameView.PAUSE);
        super.onPause();
    }
    @Override protected void onResume() {
        super.onResume();
        if (view != null) view.command(GameView.RESUME);
    }
    @SuppressWarnings("deprecation") @Override public void onBackPressed() {
        if (view != null) view.command(GameView.BACK);
    }
    @Override protected void onDestroy() {
        if (view != null) view.release();
        super.onDestroy();
        if (isFinishing()) System.exit(0); // this process holds only the game
    }
    @Override public void onQuit() { finish(); }
    @Override public void onError(String text) {
        if (isFinishing()) return;
        new AlertDialog.Builder(this).setTitle(R.string.game_failed).setMessage(text).setCancelable(false)
                .setPositiveButton(android.R.string.ok, (d, w) -> finish()).show();
    }
}

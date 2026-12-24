package org.nfh.player;

import android.content.Context;
import android.view.MotionEvent;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;

/** The 800x600 game picture. The system scaler enlarges it, so no GPU work of our own. */
final class GameView extends SurfaceView implements SurfaceHolder.Callback {
    interface Listener {
        void onQuit();
        void onError(String text);
    }
    static final int BACK = 0, WOODY = 1, PAUSE = 2, RESUME = 3;
    private static final int WIDTH = 800, HEIGHT = 600;

    static { System.loadLibrary("nfh"); }

    private final boolean stretch;
    private Listener listener;
    private long game;
    private int finger = -1;

    GameView(Context context, String data, String profile, int doubleTapMs, boolean stretch, boolean hints, Listener listener) {
        super(context);
        this.stretch = stretch;
        this.listener = listener;
        game = nativeStart(new TextPainter(data), data, profile, doubleTapMs, hints);
        getHolder().addCallback(this);
        setKeepScreenOn(true);
    }

    @Override protected void onMeasure(int widthSpec, int heightSpec) {
        int w = MeasureSpec.getSize(widthSpec), h = MeasureSpec.getSize(heightSpec);
        if (!stretch) {
            if (w * HEIGHT > h * WIDTH) w = h * WIDTH / HEIGHT;
            else h = w * HEIGHT / WIDTH;
        }
        setMeasuredDimension(w, h);
    }

    void command(int what) { if (game != 0) nativeCommand(game, what); }

    /** Ends the engine thread and frees everything native. */
    void release() {
        listener = null;
        if (game == 0) return;
        long old = game;
        game = 0;
        nativeStop(old);
    }

    @Override public void surfaceCreated(SurfaceHolder holder) { }
    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
        // The engine fixes the buffer size itself, which calls back here once more.
        if (game != 0) nativeSurface(game, holder.getSurface());
    }
    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        if (game != 0) nativeSurface(game, null);
    }

    @Override public boolean onTouchEvent(MotionEvent e) {
        if (game == 0) return false;
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
                finger = e.getPointerId(0);
                send(0, e, 0);
                break;
            case MotionEvent.ACTION_MOVE: {
                int i = e.findPointerIndex(finger);
                if (i >= 0) send(2, e, i);
                break;
            }
            case MotionEvent.ACTION_POINTER_UP:
                if (e.getPointerId(e.getActionIndex()) == finger) { send(1, e, e.getActionIndex()); finger = -1; }
                break;
            case MotionEvent.ACTION_UP:
                if (finger >= 0) send(1, e, 0);
                finger = -1;
                break;
            case MotionEvent.ACTION_CANCEL:
                send(3, e, 0);
                finger = -1;
                break;
            default:
        }
        return true;
    }
    private void send(int action, MotionEvent e, int index) {
        int w = Math.max(1, getWidth()), h = Math.max(1, getHeight());
        int x = Math.max(0, Math.min(WIDTH - 1, (int) (e.getX(index) * WIDTH / w)));
        int y = Math.max(0, Math.min(HEIGHT - 1, (int) (e.getY(index) * HEIGHT / h)));
        nativeTouch(game, action, x, y);
    }

    // From the engine thread.
    @SuppressWarnings("unused") private void onEngineQuit() {
        post(() -> { if (listener != null) listener.onQuit(); });
    }
    @SuppressWarnings("unused") private void onEngineError(byte[] text) {
        String s = new String(text, java.nio.charset.StandardCharsets.UTF_8);
        post(() -> { if (listener != null) listener.onError(s); });
    }

    private native long nativeStart(TextPainter painter, String data, String profile, int doubleTapMs, boolean hints);
    private static native void nativeSurface(long game, Surface surface);
    private static native void nativeTouch(long game, int action, int x, int y);
    private static native void nativeCommand(long game, int what);
    private static native void nativeStop(long game);
}

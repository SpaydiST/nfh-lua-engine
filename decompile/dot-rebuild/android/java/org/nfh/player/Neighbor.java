package org.nfh.player;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.os.Handler;
import android.os.HandlerThread;
import android.os.Looper;
import android.os.SystemClock;
import android.util.Log;
import android.view.View;

import java.io.DataInputStream;
import java.io.IOException;
import java.util.Iterator;
import java.util.LinkedHashMap;
import java.util.Random;

/**
 * The neighbor of the menus. Frames are decoded one at a time on a worker into two reused bitmaps;
 * the frame shown follows the clock, so a clip goes on across screens. Nothing runs while stopped.
 */
final class Neighbor {
    /** Height of the standing figure inside its frames, in frame pixels. */
    private static final float FIGURE = 278f;
    private static final int FAST_MS = Flight.FRAME, IDLE_MS = 66; // 24 and 15 fps
    private static final int MAX_W = 600, MAX_H = 400;
    private static final String STAND = "stand", LOOK = "look", WALK_IN = "walkin";
    private static final String[] IDLE_EXTRAS = {"nose", "finger", "pfurz"};

    private static final class Anim {
        String name;
        int anchorX, anchorY;
        int[] start, length;
        byte[] data;
    }

    private final AssetManager assets;
    private final Sounds sounds;
    private final Handler main = new Handler(Looper.getMainLooper());
    private final HandlerThread thread = new HandlerThread("neighbor");
    private final Handler worker;
    private final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
    private final Rect src = new Rect();
    private final RectF dst = new RectF();
    private final RectF body = new RectF();
    private final Random random = new Random();

    // worker thread only
    private final BitmapFactory.Options options = new BitmapFactory.Options();
    private final LinkedHashMap<String, Anim> cache = new LinkedHashMap<>(8, 0.75f, true);

    // main thread only
    private Bitmap front, back;
    private int anchorX, anchorY, standLoops, shownIndex;
    private String shown = STAND;
    private String playing = WALK_IN, pending;
    private long startedAt, pendingAt, lastLook; // startedAt 0: starts with its first shown frame
    // The one frame in flight: owned by the worker while decoding, by the main thread otherwise.
    private String jobName;
    private int jobIndex;
    private Bitmap jobBitmap;
    private Anim jobAnim;
    private boolean jobEnded;
    private boolean running, decoding, ready, destroyed;
    private View view;

    Neighbor(AssetManager assets, Sounds sounds) {
        this.assets = assets;
        this.sounds = sounds;
        thread.start();
        worker = new Handler(thread.getLooper());
    }

    /** For a recreated activity: he is already there. */
    void skipWalkIn() {
        if (playing.equals(WALK_IN)) playing = STAND;
    }

    private static int frameMs(String clip) {
        switch (clip) {
            case STAND:
            case "nose":
            case "finger":
                return IDLE_MS;
            default:
                return FAST_MS;
        }
    }

    private final Runnable step = new Runnable() {
        @Override public void run() {
            if (!running || decoding) return;
            long now = SystemClock.uptimeMillis();
            if (pending != null && now >= pendingAt) {
                playing = pending;
                startedAt = pendingAt;
                pending = null;
            }
            decoding = true;
            if (back == null) back = Bitmap.createBitmap(MAX_W, MAX_H, Bitmap.Config.ARGB_8888);
            jobBitmap = back;
            jobName = playing;
            jobIndex = startedAt == 0 ? 0 : (int) Math.max(0, (now - startedAt) / frameMs(playing));
            worker.post(decodeJob);
        }
    };

    private final Runnable decodeJob = new Runnable() {
        @Override public void run() {
            decode(jobName, jobIndex, jobBitmap);
            main.post(showJob);
        }
    };

    private final Runnable showJob = new Runnable() {
        @Override public void run() { show(); }
    };

    private void decode(String name, int index, Bitmap target) {
        Anim a = null;
        Bitmap decoded = null;
        boolean ended = false;
        try {
            a = load(name);
            if (index >= a.length.length) {
                ended = true;
            } else {
                options.inMutable = true;
                options.inBitmap = target;
                try {
                    decoded = BitmapFactory.decodeByteArray(a.data, a.start[index], a.length[index], options);
                } catch (IllegalArgumentException e) {
                    options.inBitmap = null;
                    decoded = BitmapFactory.decodeByteArray(a.data, a.start[index], a.length[index], options);
                }
            }
        } catch (IOException | RuntimeException e) {
            Log.i("nfh", "no animation " + name);
        }
        jobAnim = a;
        jobEnded = ended;
        jobBitmap = decoded;
    }

    private Anim load(String name) throws IOException {
        Anim a = cache.get(name);
        if (a != null) return a;
        a = new Anim();
        a.name = name;
        try (DataInputStream in = new DataInputStream(assets.open("anim/" + name + ".bin"))) {
            int count = in.readInt();
            a.anchorX = in.readInt();
            a.anchorY = in.readInt();
            a.start = new int[count];
            a.length = new int[count];
            int total = 0;
            for (int i = 0; i < count; i++) {
                a.length[i] = in.readInt();
                a.start[i] = total;
                total += a.length[i];
            }
            a.data = new byte[total];
            in.readFully(a.data);
        }
        cache.put(name, a);
        // The idle clip and the three used last stay.
        for (Iterator<String> i = cache.keySet().iterator(); cache.size() > 4 && i.hasNext(); )
            if (!i.next().equals(STAND)) i.remove();
        return a;
    }

    private void show() {
        decoding = false;
        Bitmap b = jobBitmap;
        Anim a = jobAnim;
        if (destroyed) {
            if (b != null) b.recycle();
            return;
        }
        long now = SystemClock.uptimeMillis();
        if (jobEnded) {
            if (jobName.equals(playing)) next(now);
            if (running) schedule(0);
            return;
        }
        if (a == null || b == null) {
            // Without the idle animation there is nothing to show; otherwise fall back to it.
            if (!jobName.equals(STAND)) {
                if (jobName.equals(playing)) {
                    playing = STAND;
                    startedAt = 0;
                }
                if (running) schedule(IDLE_MS);
            }
            return;
        }
        back = front;
        front = b;
        anchorX = a.anchorX;
        anchorY = a.anchorY;
        shown = jobName;
        shownIndex = jobIndex;
        ready = true;
        if (startedAt == 0 && jobName.equals(playing)) startedAt = now;
        if (view != null) view.invalidate();
        if (running) {
            int ms = frameMs(playing);
            long wait = ms - Math.max(0, now - startedAt) % ms;
            if (pending != null) wait = Math.min(wait, Math.max(0, pendingAt - now));
            schedule(wait);
        }
    }

    /** The playing clip is over: back to standing, now and then something else. */
    private void next(long now) {
        if (playing.equals(STAND) && ++standLoops % 2 == 0) playing = IDLE_EXTRAS[random.nextInt(IDLE_EXTRAS.length)];
        else playing = STAND;
        startedAt = now;
    }

    private void schedule(long delay) {
        main.removeCallbacks(step); // never two loops
        main.postDelayed(step, delay);
    }

    void start(View v) {
        view = v;
        if (running || destroyed) return;
        running = true;
        schedule(0);
    }

    void stop() {
        running = false;
        view = null;
        main.removeCallbacks(step);
    }

    /** Reads the clip, then runs ready on the main thread, so that a following play() starts on time. */
    void prepare(final String clip, final Runnable ready) {
        worker.post(new Runnable() {
            @Override public void run() {
                try {
                    load(clip);
                } catch (IOException | RuntimeException e) {
                    Log.i("nfh", "no animation " + clip);
                }
                main.post(ready);
            }
        });
    }

    /** Plays clip after delay ms; it is read meanwhile. */
    void play(final String clip, long delay) {
        pending = clip;
        pendingAt = SystemClock.uptimeMillis() + delay;
        worker.post(new Runnable() {
            @Override public void run() {
                try {
                    load(clip);
                } catch (IOException | RuntimeException e) {
                    Log.i("nfh", "no animation " + clip);
                }
            }
        });
        if (running && !decoding) schedule(0);
    }

    private boolean idle() {
        if (pending != null) return false;
        if (playing.equals(STAND) || playing.equals(LOOK)) return true;
        for (String s : IDLE_EXTRAS) if (playing.equals(s)) return true;
        return false;
    }

    /** The selection moved: now and then he looks at the buttons. */
    void look() {
        long now = SystemClock.uptimeMillis();
        if (!ready || !playing.equals(STAND) || pending != null || now - lastLook < 4000 || random.nextInt(3) != 0) return;
        lastLook = now;
        play(LOOK, 0);
    }

    /** Plays a reaction when the figure is tapped. */
    boolean tap(float x, float y) {
        if (!ready || !body.contains(x, y)) return false;
        if (idle()) {
            int i = random.nextInt(3);
            play(i == 0 ? "bodyhit" : i == 1 ? "fusshit" : "pfurz", 0);
            sounds.play(i == 2 ? "na_fart1" : i == 1 ? "na_aaa_hurt3" : "na_aaa_hurt1");
        }
        return true;
    }

    // He comes back into the picture drawn for a narrow screen: on a wider one he would pop up in
    // the middle of the margin. From the frame he reappears, start him off screen and ease home.
    private static final float REAPPEAR_RIGHT = -140; // his right edge then, frame pixels from the feet
    private static final int EASE_FRAMES = 10;

    private float entrance(float x, float scale) {
        int first = shown.equals(WALK_IN) ? 0 : shown.equals("bodyhit") ? 10 : shown.equals("kopfhit") ? 9 : -1;
        if (first < 0 || shownIndex < first || shownIndex >= first + EASE_FRAMES) return 0;
        float way = Math.max(0, x + REAPPEAR_RIGHT * scale);
        return -way * (EASE_FRAMES - (shownIndex - first)) / EASE_FRAMES;
    }

    /** Draws with the feet at (x, y) and the standing figure the given height. */
    void draw(Canvas c, float x, float y, float height) {
        body.set(x - height * 0.32f, y - height, x + height * 0.32f, y);
        if (!ready || front == null) return;
        float s = height / FIGURE;
        src.set(0, 0, front.getWidth(), front.getHeight());
        float left = x + entrance(x, s) - anchorX * s;
        dst.set(left, y - anchorY * s, left + src.right * s, y + (src.bottom - anchorY) * s);
        c.drawBitmap(front, src, dst, paint);
    }

    void destroy() {
        stop();
        destroyed = true;
        thread.quit();
        try {
            thread.join(500);
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
        if (!thread.isAlive()) {
            if (front != null) front.recycle();
            if (back != null) back.recycle();
        }
        front = back = null;
        ready = false;
    }
}

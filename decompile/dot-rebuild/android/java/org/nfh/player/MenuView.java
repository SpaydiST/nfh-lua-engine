package org.nfh.player;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.os.SystemClock;
import android.view.MotionEvent;

import java.util.Random;

/**
 * Town backdrop with the neighbor on the left and items in a column right of centre. A chosen label
 * flies into him; its action follows once the hit has played.
 */
abstract class MenuView extends ScreenView {
    private final Random random = new Random();
    private boolean flying, ducks;
    private int flownIndex = -1, zone, flight;
    private Runnable afterwards;
    private long takeOff;
    private float fromX, contactX, flyY, flySize, halfWidth;
    private String flyLabel;

    MenuView(LauncherActivity host) {
        super(host);
    }

    protected final float columnX() { return safe.left + safe.width() * 0.66f; }

    protected final float columnWidth() { return safe.width() * 0.58f; }

    private float feetX() { return safe.left + safe.width() * 0.21f; }

    private float ground() { return safe.top + 80 * unit; }

    private float figure() { return 50 * unit; }

    @Override protected boolean locked() { return flying; }

    @Override protected void activate(Item item) {
        if (item.instant) {
            super.activate(item);
            return;
        }
        flying = true;
        flownIndex = item.stays ? -1 : items.indexOf(item);
        flyLabel = item.label;
        flySize = item.selectedSize;
        halfWidth = text.width(flyLabel, flySize) / 2;
        fromX = item.x;
        flyY = Math.min(item.y, ground() - 4 * unit);
        // A very long label still has to travel to the left.
        contactX = Math.min(feetX() + figure() * 0.18f + halfWidth, fromX - figure() * 0.1f);
        takeOff = 0;
        zone = Flight.zone(flyY, ground() - figure(), figure());
        ducks = zone == Flight.HEAD && random.nextInt(3) == 0;
        // The frame of each clip where the label touches him (or passes over his ducked head).
        final String clip = ducks ? "duck" : zone == Flight.HEAD ? "kopfhit" : zone == Flight.BODY ? "bodyhit" : "fusshit";
        final int impact = ducks ? 5 : zone == Flight.FEET ? 2 : 3;
        final int id = ++flight;
        host.neighbor.prepare(clip, new Runnable() {
            @Override public void run() {
                if (!flying || id != flight) return;
                takeOff = SystemClock.uptimeMillis();
                host.sounds.play("na_swish1");
                host.neighbor.play(clip, Flight.clipDelay(impact, Flight.FRAME));
                postDelayed(hit, Flight.TIME);
                postDelayed(land, Flight.TIME + Flight.AFTER);
                invalidate();
            }
        });
        if (item.stays) {
            afterwards = null;
            item.action.run();
        } else {
            afterwards = item.action;
        }
        invalidate();
    }

    private final Runnable hit = new Runnable() {
        @Override public void run() {
            if (ducks) return;
            host.sounds.play("na_kill_hits1");
            int i = random.nextInt(3);
            host.sounds.play(i == 0 ? "na_aaa_hurt1" : i == 1 ? "na_aaa_hurt3" : "na_aaa_hurt4");
        }
    };

    private final Runnable land = new Runnable() {
        @Override public void run() {
            Runnable action = afterwards;
            endFlight();
            if (action != null) action.run();
        }
    };

    private void endFlight() {
        flying = false;
        afterwards = null;
        flownIndex = -1;
        removeCallbacks(hit);
        removeCallbacks(land);
        invalidate();
    }

    @Override boolean cancelFlight() {
        if (!flying) return false;
        endFlight();
        return true;
    }

    @Override protected void selectionMoved() {
        host.neighbor.look();
    }

    @Override protected void drawScreen(Canvas c) {
        drawCover(c, "menu");
        host.neighbor.draw(c, feetX(), ground(), figure());
        drawContent(c);
        if (flying) {
            float x = takeOff == 0 ? fromX
                    : Flight.x(fromX, contactX, SystemClock.uptimeMillis() - takeOff, zone, ducks, figure());
            if (x + halfWidth > 0) {
                text.draw(c, flyLabel, x, flyY, flySize, MenuText.YELLOW, MenuText.BLACK, 0.2f, true,
                        Paint.Align.CENTER);
                postInvalidateOnAnimation();
            }
        }
    }

    protected void drawContent(Canvas c) {
        for (int i = 0; i < items.size(); i++)
            if (i != flownIndex) drawItem(c, items.get(i), i == selected);
    }

    @Override protected boolean touchOther(MotionEvent e) {
        return e.getActionMasked() == MotionEvent.ACTION_UP && host.neighbor.tap(e.getX(), e.getY());
    }

    static final class Main extends MenuView {
        Main(LauncherActivity host) {
            super(host);
        }

        @Override protected boolean showBack() { return false; }

        @Override protected void build() {
            int[] labels = {R.string.play, R.string.games, R.string.settings, R.string.about, R.string.exit};
            Runnable[] actions = {
                    new Runnable() { @Override public void run() { host.playCurrent(); } },
                    new Runnable() { @Override public void run() { host.open(LauncherActivity.GAMES); } },
                    new Runnable() { @Override public void run() { host.open(LauncherActivity.SETTINGS); } },
                    new Runnable() { @Override public void run() { host.open(LauncherActivity.ABOUT); } },
                    new Runnable() { @Override public void run() { host.finish(); } }};
            for (int i = 0; i < labels.length; i++)
                add(caps(labels[i]), columnX(), safe.top + (38 + i * 11.5f) * unit, 7.2f * unit, columnWidth(), actions[i]);
        }

        @Override protected void drawContent(Canvas c) {
            Bitmap logo = host.art.get("logo");
            float x = safe.centerX();
            if (logo != null) {
                float h = 27 * unit, w = h * logo.getWidth() / logo.getHeight();
                drawBitmap(c, logo, x - w / 2, safe.top + unit, x + w / 2, safe.top + unit + h);
            } else {
                drawTitle(c, caps(R.string.app_name), x, safe.top + 14 * unit, 10 * unit);
            }
            super.drawContent(c);
        }
    }

    static final class Settings extends MenuView {
        private String title;

        Settings(LauncherActivity host) {
            super(host);
        }

        @Override protected void build() {
            title = caps(R.string.settings_title);
            final android.content.SharedPreferences p = GameStore.prefs(host);
            float y = safe.top + 36 * unit, step = 13 * unit, size = 6 * unit;
            final int tap = p.getInt("doubleTapMs", 300);
            add(caps(R.string.set_tap, tap), columnX(), y, size, columnWidth(), new Runnable() {
                @Override public void run() {
                    p.edit().putInt("doubleTapMs", tap == 250 ? 300 : tap == 300 ? 400 : 250).apply();
                    rebuild();
                }
            }).stays = true;
            toggle("stretch", false, R.string.set_picture, R.string.picture_stretch, R.string.picture_43, y + step, size);
            toggle("hints", true, R.string.set_hints, R.string.on, R.string.off, y + 2 * step, size);
            toggle("sounds", true, R.string.set_sounds, R.string.on, R.string.off, y + 3 * step, size);
        }

        private void toggle(final String key, boolean initial, int format, int yes, int no, float y, float size) {
            final android.content.SharedPreferences p = GameStore.prefs(host);
            final boolean value = p.getBoolean(key, initial);
            add(caps(format, getResources().getString(value ? yes : no)), columnX(), y, size, columnWidth(),
                    new Runnable() {
                        @Override public void run() {
                            p.edit().putBoolean(key, !value).apply();
                            rebuild();
                        }
                    }).stays = true;
        }

        @Override protected void drawContent(Canvas c) {
            drawTitle(c, title, safe.centerX(), safe.top + 10 * unit, 7 * unit);
            super.drawContent(c);
        }
    }

    static final class Import extends MenuView {
        private String title, status = "", amount = "";
        private java.util.List<String> help;
        private long shownMb = -1;
        private int shownState = -1;

        Import(LauncherActivity host) {
            super(host);
        }

        @Override protected void build() {
            final Importer importer = host.importer;
            title = caps(importer.busy() && importer.builtIn != null ? R.string.install_title : R.string.import_title);
            help = body.wrap(caps(R.string.import_help), 4.2f * unit, columnWidth() * 0.9f);
            shownState = -1;
            if (importer.busy()) {
                add(caps(R.string.cancel), columnX(), safe.top + 76 * unit, 6.5f * unit, columnWidth(), new Runnable() {
                    @Override public void run() { importer.cancel(); }
                }).instant = true;
            } else {
                boolean restore = !BuiltIn.missing(host).isEmpty();
                float first = restore ? 53 : 56, step = restore ? 13 : 16;
                add(caps(R.string.import_folder), columnX(), safe.top + first * unit, 6.5f * unit, columnWidth(), new Runnable() {
                    @Override public void run() { host.pick(false); }
                });
                add(caps(R.string.import_zip), columnX(), safe.top + (first + step) * unit, 6.5f * unit, columnWidth(), new Runnable() {
                    @Override public void run() { host.pick(true); }
                });
                if (restore) {
                    add(caps(R.string.restore_builtin), columnX(), safe.top + (first + 2 * step) * unit, 5.5f * unit,
                            columnWidth(), new Runnable() {
                                @Override public void run() { host.installBuiltIn(); }
                            });
                }
            }
        }

        private Importer importer() { return host.importer; }

        /** Refreshes the texts only when the shown numbers change. */
        private void update() {
            Importer importer = host.importer;
            long mb = importer.done >> 20;
            int state = importer.state;
            if (mb == shownMb && state == shownState) return;
            shownMb = mb;
            shownState = state;
            status = caps(state == Importer.SEARCHING ? R.string.searching
                    : state == Importer.CHECKING ? R.string.checking : R.string.importing);
            long total = importer.total;
            amount = total > 0 ? caps(R.string.progress_mb, mb, total >> 20) : caps(R.string.progress_mb_only, mb);
        }

        @Override protected void drawContent(Canvas c) {
            drawTitle(c, title, safe.centerX(), safe.top + 10 * unit, 7 * unit);
            float x = columnX();
            if (host.importer.busy()) {
                update();
                drawTitle(c, status, x, safe.top + 37 * unit, 6 * unit);
                if (importer().gameName != null && !importer().gameName.isEmpty())
                    drawTitle(c, upper(importer().gameName), x, safe.top + 27 * unit,
                            text.fit(upper(importer().gameName), 6 * unit, columnWidth()));
                float w = columnWidth() * 0.9f, h = w / 6, top = safe.top + 44 * unit;
                float l = x - w / 2;
                long total = host.importer.total;
                float part = total > 0 ? Math.min(1f, (float) host.importer.done / total) : 0;
                Bitmap back = host.art.get("progress_back"), front = host.art.get("progress_front");
                if (back != null && front != null) {
                    drawBitmap(c, back, l, top, l + w, top + h);
                    c.save();
                    c.clipRect(l, top, l + w * part, top + h);
                    drawBitmap(c, front, l, top, l + w, top + h);
                    c.restore();
                } else {
                    fill(c, l, top, l + w, top + h, h / 2, 0xFF1C5C8C);
                    if (part > 0) fill(c, l, top, l + w * part, top + h, h / 2, 0xFF4CC22A);
                }
                text.draw(c, amount, x, top + h + 6 * unit, 4.5f * unit, MenuText.WHITE, MenuText.BLACK,
                        0.22f, false, Paint.Align.CENTER);
            } else {
                for (int i = 0; i < help.size(); i++) {
                    body.draw(c, help.get(i), x, safe.top + (28 + i * 5.5f) * unit, 4.2f * unit, MenuText.WHITE,
                            MenuText.BLACK, 0.22f, false, Paint.Align.CENTER);
                }
            }
            super.drawContent(c);
        }
    }
}

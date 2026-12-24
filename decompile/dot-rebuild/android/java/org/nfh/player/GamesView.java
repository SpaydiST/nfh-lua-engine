package org.nfh.player;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.view.MotionEvent;

import java.text.DateFormat;
import java.util.ArrayList;
import java.util.Date;
import java.util.List;

/**
 * The list on the ruled sheet, the chosen game's description on the yellow note. Coordinates are
 * those of the 800x600 picture, fitted into the screen.
 */
final class GamesView extends ScreenView {
    private static final float LIST_X = 405, LIST_R = 768, LIST_TOP = 122, LIST_BOTTOM = 506, ROW = 48;

    private final List<GameStore.Game> games = new ArrayList<>();
    private final List<String> names = new ArrayList<>();
    private final List<Float> sizes = new ArrayList<>();
    private final List<String> note = new ArrayList<>();
    private String title, empty;
    private float noteTop, plateTop, s, ox, oy, scroll, downY, downScroll, noteSize;
    private int chosen = -1;
    private boolean dragging;

    GamesView(LauncherActivity host) {
        super(host);
    }

    /** Reads the games again. */
    void reload() {
        games.clear();
        games.addAll(GameStore.list(host));
        GameStore.Game current = GameStore.current(host);
        chosen = games.isEmpty() ? -1 : 0;
        for (int i = 0; current != null && i < games.size(); i++)
            if (games.get(i).id.equals(current.id)) chosen = i;
        scroll = 0;
        rebuild();
        reveal();
    }

    private float sx(float x) { return ox + x * s; }

    private float sy(float y) { return oy + y * s; }

    @Override protected void build() {
        s = Math.min(safe.width() / 800f, safe.height() / 600f);
        ox = safe.centerX() - 400 * s;
        oy = safe.centerY() - 300 * s;
        title = caps(R.string.games_title);
        empty = caps(R.string.games_empty);
        names.clear();
        sizes.clear();
        for (GameStore.Game g : games) {
            String n = upper(g.name);
            names.add(n);
            sizes.add(text.fit(n, 26 * s, (LIST_R - LIST_X - 20) * s));
        }
        float x = sx(222), size = 29 * s, width = 320 * s;
        final GameStore.Game g = chosen >= 0 && chosen < games.size() ? games.get(chosen) : null;
        if (g != null) {
            add(caps(R.string.play), x, sy(418), size, width, new Runnable() {
                @Override public void run() { host.play(g); }
            });
            add(caps(R.string.rename), x, sy(456), size, width, new Runnable() {
                @Override public void run() { host.rename(g); }
            });
            add(caps(R.string.delete), x, sy(494), size, width, new Runnable() {
                @Override public void run() { host.delete(g); }
            });
        }
        plateTop = g != null ? 397 : 428;
        add(caps(R.string.add), x, sy(g != null ? 532 : 454), size, width, new Runnable() {
            @Override public void run() { host.open(LauncherActivity.IMPORT); }
        });
        buildNote(g);
        clampScroll();
    }

    private void buildNote(GameStore.Game g) {
        note.clear();
        noteSize = 21 * s;
        float width = 260 * s;
        noteTop = 188;
        if (g == null) { // how to add the first game
            note.addAll(body.wrap(caps(R.string.games_howto), noteSize, 280 * s));
            noteTop = 273 - (note.size() - 1) * 21 * 1.15f / 2;
            return;
        }
        List<String> name = body.wrap(upper(g.name), noteSize, width);
        note.addAll(name.subList(0, Math.min(3, name.size())));
        note.addAll(body.wrap(caps(g.kind.equals("mod") ? R.string.kind_mod : R.string.kind_game), noteSize, width));
        note.add(caps(R.string.size_mb, g.size >> 20));
        note.add(caps(R.string.added, DateFormat.getDateInstance(DateFormat.SHORT).format(new Date(g.date))));
    }

    private void clampScroll() {
        float max = Math.max(0, games.size() * ROW - (LIST_BOTTOM - LIST_TOP));
        scroll = Math.max(0, Math.min(scroll, max));
    }

    private void reveal() {
        if (chosen < 0) return;
        scroll = Math.max(scroll, (chosen + 1) * ROW - (LIST_BOTTOM - LIST_TOP));
        scroll = Math.min(scroll, chosen * ROW);
        clampScroll();
        invalidate();
    }

    private void chooseRow(int row) {
        chosen = row;
        selected = 0;
        host.sounds.play(Sounds.HOVER);
        rebuild();
    }

    @Override protected void move(int delta) {
        if (games.isEmpty()) return;
        chooseRow((chosen + delta + games.size()) % games.size());
        reveal();
    }

    @Override protected void moveSide(int delta) {
        super.move(delta); // up and down pick the game, left and right the action
    }

    @Override protected void drawScreen(Canvas c) {
        Bitmap papers = host.art.get("papers");
        if (papers != null) {
            // One wide picture around the 800x600 stage; the same dark wallpaper colour beyond it.
            c.drawColor(0xFF1B101F);
            float half = 300f * papers.getWidth() / papers.getHeight();
            drawBitmap(c, papers, sx(400 - half), sy(0), sx(400 + half), sy(600));
        } else {
            drawCover(c, "papers");
            fill(c, sx(62), sy(155), sx(382), sy(388), 8 * s, 0xFFF4DF8C);
            fill(c, sx(392), sy(100), sx(785), sy(540), 8 * s, 0xFFF3EBD2);
        }
        // A dark plate keeps the actions readable over the photos.
        fill(c, sx(82), sy(plateTop), sx(362), sy(plateTop + (plateTop < 400 ? 158 : 52)), 14 * s, 0xB0160C1C);
        drawTitle(c, title, sx(400), sy(52), 40 * s);
        float y = sy(noteTop);
        for (int i = 0; i < note.size() && i < 9; i++, y += noteSize * 1.15f)
            body.draw(c, note.get(i), sx(218), y, noteSize, MenuText.INK, 0, 0, false, Paint.Align.CENTER);
        c.save();
        c.clipRect(sx(LIST_X - 10), sy(LIST_TOP), sx(LIST_R + 10), sy(LIST_BOTTOM));
        float x = sx((LIST_X + LIST_R) / 2);
        if (games.isEmpty())
            text.draw(c, empty, x, sy(200), 26 * s, MenuText.INK, 0, 0, false, Paint.Align.CENTER);
        for (int i = 0; i < names.size(); i++) {
            float cy = sy(LIST_TOP + i * ROW + ROW / 2 - scroll);
            if (i == chosen)
                text.draw(c, names.get(i), x, cy, sizes.get(i), MenuText.YELLOW, MenuText.BLACK, 0.22f, true, Paint.Align.CENTER);
            else
                text.draw(c, names.get(i), x, cy, sizes.get(i) * 0.9f, MenuText.INK, 0, 0, false, Paint.Align.CENTER);
        }
        c.restore();
        for (int i = 0; i < items.size(); i++) drawItem(c, items.get(i), i == selected);
    }

    @Override protected boolean touchOther(MotionEvent e) {
        float x = (e.getX() - ox) / s, y = (e.getY() - oy) / s;
        boolean inList = x >= LIST_X - 10 && x <= LIST_R + 10 && y >= LIST_TOP && y <= LIST_BOTTOM;
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
                dragging = false;
                downY = inList ? y : Float.NaN;
                downScroll = scroll;
                break;
            case MotionEvent.ACTION_MOVE:
                if (Float.isNaN(downY)) break;
                if (Math.abs(y - downY) > 10) dragging = true;
                if (dragging) {
                    scroll = downScroll - (y - downY);
                    clampScroll();
                    invalidate();
                }
                break;
            case MotionEvent.ACTION_UP:
                if (!dragging && inList && !Float.isNaN(downY)) {
                    int row = (int) ((y - LIST_TOP + scroll) / ROW);
                    if (row >= 0 && row < games.size()) chooseRow(row);
                }
                break;
            default:
                break;
        }
        return true;
    }
}

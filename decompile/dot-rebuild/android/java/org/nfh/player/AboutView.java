package org.nfh.player;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;

import java.util.List;

/** The author with his words in a speech bubble, and the button to the Discord server. */
final class AboutView extends ScreenView {
    static final String DISCORD = "https://discord.gg/pQT7FrDEHf";
    private static final int BLURPLE = 0xFF5865F2, BLURPLE_LIT = 0xFF7480FF, BUBBLE = 0xF0FFF6D8, INK = 0xFF3A2410;

    private final Path tail = new Path();
    private String title, name, button, caption;
    private List<String> words;
    private float size, left, right, top, bottom, faceX, faceY, face;

    AboutView(LauncherActivity host) {
        super(host);
    }

    @Override protected void build() {
        title = caps(R.string.about);
        name = caps(R.string.author_name);
        button = caps(R.string.discord);
        caption = getResources().getString(R.string.discord_caption);
        face = Math.min(20 * unit, safe.width() * 0.12f);
        faceX = safe.left + safe.width() * 0.2f;
        faceY = safe.top + 40 * unit;
        left = safe.left + safe.width() * 0.37f;
        right = safe.left + safe.width() * 0.95f;
        top = safe.top + 18 * unit;
        bottom = safe.top + 66 * unit;
        String text = getResources().getString(
                BuiltIn.available(host) ? R.string.about_text_builtin : R.string.about_text, host.version());
        size = 5.4f * unit;
        while (true) {
            words = body.wrap(text, size, (right - left) * 0.9f);
            if (words.size() * size * 1.25f <= (bottom - top) * 0.9f || size < 2 * unit) break;
            size *= 0.94f;
        }
        Item discord = add(button, (left + right) / 2, safe.top + 77 * unit, 6 * unit, (right - left) * 0.6f,
                new Runnable() { @Override public void run() { host.openLink(DISCORD); } });
        float half = Math.min((right - left) * 0.42f, 40 * unit);
        discord.hit.set(discord.x - half, discord.y - 7 * unit, discord.x + half, discord.y + 7 * unit);
    }

    @Override protected void drawScreen(Canvas c) {
        drawCover(c, "menu");
        c.drawColor(0x66000000);
        drawTitle(c, title, safe.centerX(), safe.top + 9 * unit, 7 * unit);

        Bitmap avatar = host.art.get("avatar");
        fill(c, faceX - face * 1.05f, faceY - face * 1.05f, faceX + face * 1.05f, faceY + face * 1.05f,
                face * 1.05f, MenuText.YELLOW);
        if (avatar != null) drawBitmap(c, avatar, faceX - face, faceY - face, faceX + face, faceY + face);
        text.draw(c, name, faceX, faceY + face + 8 * unit, 8 * unit, MenuText.YELLOW, MenuText.BLACK, 0.2f, true,
                Paint.Align.CENTER);

        fill(c, left, top, right, bottom, 4 * unit, BUBBLE);
        tail.rewind();
        tail.moveTo(left + unit, faceY - 4 * unit);
        tail.lineTo(faceX + face * 1.15f, faceY);
        tail.lineTo(left + unit, faceY + 4 * unit);
        tail.close();
        paint.setColor(BUBBLE);
        c.drawPath(tail, paint);
        paint.setColor(0xFF000000);
        float y = (top + bottom) / 2 - (words.size() - 1) * size * 0.625f;
        for (String line : words) {
            body.draw(c, line, (left + right) / 2, y, size, INK, 0, 0, false, Paint.Align.CENTER);
            y += size * 1.25f;
        }

        Item b = items.get(0);
        float h = b.hit.height();
        fill(c, b.hit.left - 0.6f * unit, b.hit.top - 0.6f * unit, b.hit.right + 0.6f * unit,
                b.hit.bottom + 0.6f * unit, 4 * unit, MenuText.BLACK);
        fill(c, b.hit.left, b.hit.top, b.hit.right, b.hit.bottom, 3.5f * unit, isPressed(b) ? BLURPLE : BLURPLE_LIT);
        Bitmap icon = host.art.get("discord");
        float textX = b.x;
        if (icon != null) {
            float w = h * icon.getWidth() / icon.getHeight();
            drawBitmap(c, icon, b.hit.left + unit, b.hit.top, b.hit.left + unit + w, b.hit.bottom);
            textX += w / 2;
        }
        float room = (b.hit.right - textX) * 1.85f;
        text.draw(c, button, textX, b.y - 2.4f * unit, text.fit(button, 5.6f * unit, room), MenuText.WHITE,
                MenuText.BLACK, 0.2f, false, Paint.Align.CENTER);
        body.draw(c, caption, textX, b.y + 3.6f * unit, body.fit(caption, 3.8f * unit, room), MenuText.YELLOW,
                MenuText.BLACK, 0.2f, false, Paint.Align.CENTER);
    }
}

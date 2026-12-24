package org.nfh.player;

import android.content.res.AssetManager;
import android.graphics.Canvas;
import android.graphics.Rect;
import android.graphics.Paint;
import android.graphics.Typeface;

import java.util.ArrayList;
import java.util.List;

/**
 * The console lettering: caps with an outline pass then a fill pass. A build given the game's fonts
 * uses their comic face (already slanted); otherwise the system's black face, slanted here.
 */
final class MenuText {
    static final int WHITE = 0xFFFFFFFF, BLUE = 0xFF7FB2F0, PALE = 0xFFE8F3FF, YELLOW = 0xFFFFD21E,
            BLACK = 0xFF000000, GREY = 0xFFE4E4E4, INK = 0xFF2A1C08;

    private static final Typeface[] LOADED = new Typeface[2]; // bold, body
    private static boolean tried;

    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.SUBPIXEL_TEXT_FLAG);
    private final float scale, centre; // of the face: size correction, baseline below the middle
    final boolean comic; // the game's face was built in

    /** body chooses the lighter face, for running text. */
    MenuText(AssetManager assets, boolean body) {
        if (!tried) {
            tried = true;
            LOADED[0] = load(assets, "font/acmesab.ttf");
            LOADED[1] = load(assets, "font/acmesa.ttf");
        }
        Typeface face = LOADED[body ? 1 : 0];
        comic = face != null;
        paint.setStrokeJoin(Paint.Join.ROUND);
        if (face != null) {
            paint.setTypeface(face);
        } else {
            paint.setTypeface(Typeface.create("sans-serif-black", Typeface.NORMAL));
            paint.setTextSkewX(-0.2f);
        }
        // Keep capitals the height the layout was made for, whatever the face.
        Rect cap = new Rect();
        paint.setTextSize(100);
        paint.getTextBounds("Н", 0, 1, cap);
        float height = cap.height() > 0 ? cap.height() / 100f : 0.72f;
        scale = Math.max(0.85f, Math.min(1.25f, 0.72f / height));
        centre = height * scale / 2;
    }

    private static Typeface load(AssetManager assets, String path) {
        try {
            assets.open(path).close();
            return Typeface.createFromAsset(assets, path);
        } catch (java.io.IOException | RuntimeException e) {
            return null;
        }
    }

    float width(String s, float size) {
        paint.setTextSize(size * scale);
        paint.setStyle(Paint.Style.FILL);
        return paint.measureText(Glyphs.clean(s));
    }

    /** Largest size not above the given one at which s fits into maxWidth. */
    float fit(String s, float size, float maxWidth) {
        float w = width(s, size) + size * 0.3f;
        return w > maxWidth && maxWidth > 0 ? size * maxWidth / w : size;
    }

    /** y is the vertical centre of the capitals. outline 0 draws no outline. */
    void draw(Canvas c, String s, float x, float y, float size, int fill, int outline,
              float outlineWidth, boolean shadow, Paint.Align align) {
        s = Glyphs.clean(s);
        paint.setTextSize(size * scale);
        paint.setTextAlign(align);
        float base = y + size * centre;
        if (outline != 0) {
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(size * outlineWidth);
            if (shadow) {
                paint.setColor(0x80000000);
                c.drawText(s, x + size * 0.09f, base + size * 0.09f, paint);
            }
            paint.setColor(outline);
            c.drawText(s, x, base, paint);
        }
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(fill);
        c.drawText(s, x, base, paint);
    }

    List<String> wrap(String s, float size, float maxWidth) {
        ArrayList<String> lines = new ArrayList<>();
        StringBuilder line = new StringBuilder();
        for (String word : Glyphs.clean(s).split(" ")) {
            if (line.length() > 0 && width(line + " " + word, size) > maxWidth) {
                lines.add(line.toString());
                line.setLength(0);
            }
            if (line.length() > 0) line.append(' ');
            line.append(word);
            while (width(line.toString(), size) > maxWidth && line.length() > 1) {
                int n = line.length() - 1;
                while (n > 1 && width(line.substring(0, n), size) > maxWidth) n--;
                lines.add(line.substring(0, n));
                line.delete(0, n);
            }
        }
        if (line.length() > 0) lines.add(line.toString());
        return lines;
    }
}

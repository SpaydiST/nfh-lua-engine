package org.nfh.player;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.Typeface;
import java.io.File;
import java.io.IOException;
import java.io.RandomAccessFile;
import java.nio.ByteBuffer;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

/** Draws one line of text as coverage bytes with the game's own fonts. Called on the engine thread only. */
final class TextPainter {
    private static final class Face {
        String family, full;
        boolean bold, italic;
        float ascent, descent; // Windows cell metrics, per em
        Typeface type;
    }
    private final List<Face> faces = new ArrayList<>();
    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.SUBPIXEL_TEXT_FLAG);
    private final Rect ink = new Rect();
    private final Canvas canvas = new Canvas();

    TextPainter(String data) {
        File[] files = new File(data).listFiles();
        if (files == null) return;
        for (File file : files) {
            String low = file.getName().toLowerCase(Locale.ROOT);
            if (!(low.endsWith(".ttf") || low.endsWith(".otf")) || file.length() > 8 << 20) continue;
            try {
                Face face = read(file);
                if (face != null) faces.add(face);
            } catch (IOException | RuntimeException ignored) {
                // An unusable font leaves the system one.
            }
        }
    }

    private static Face read(File file) throws IOException {
        try (RandomAccessFile in = new RandomAccessFile(file, "r")) {
            in.seek(4);
            int tables = in.readUnsignedShort();
            long head = 0, os2 = 0, name = 0;
            for (int i = 0; i < Math.min(tables, 64); i++) {
                in.seek(12 + 16L * i);
                int tag = in.readInt();
                in.readInt();
                long offset = in.readInt() & 0xffffffffL;
                if (tag == 0x68656164) head = offset;
                else if (tag == 0x4f532f32) os2 = offset;
                else if (tag == 0x6e616d65) name = offset;
            }
            if (head == 0 || name == 0) return null;
            Face face = new Face();
            in.seek(head + 18);
            float em = in.readUnsignedShort();
            in.seek(head + 44);
            int style = in.readUnsignedShort();
            face.bold = (style & 1) != 0;
            face.italic = (style & 2) != 0;
            if (os2 != 0 && em > 0) {
                in.seek(os2 + 74);
                face.ascent = in.readUnsignedShort() / em;
                face.descent = in.readUnsignedShort() / em;
            }
            in.seek(name + 2);
            int count = in.readUnsignedShort(), strings = in.readUnsignedShort();
            for (int i = 0; i < Math.min(count, 200); i++) {
                in.seek(name + 6 + 12L * i);
                int platform = in.readUnsignedShort();
                in.readUnsignedShort();
                int language = in.readUnsignedShort(), id = in.readUnsignedShort();
                int length = in.readUnsignedShort(), offset = in.readUnsignedShort();
                if ((id != 1 && id != 4) || length > 256) continue;
                byte[] raw = new byte[length];
                in.seek(name + strings + offset);
                in.readFully(raw);
                Charset charset = platform == 1 ? StandardCharsets.ISO_8859_1 : StandardCharsets.UTF_16BE;
                boolean english = platform == 3 && language == 0x409;
                String text = new String(raw, charset).trim();
                if (id == 1 && (face.family == null || english)) face.family = text;
                if (id == 4 && (face.full == null || english)) face.full = text;
            }
            if (face.family == null) return null;
            face.type = Typeface.createFromFile(file);
            return face;
        }
    }

    private Face find(String family, boolean bold, boolean italic) {
        Face best = null;
        int score = -1;
        for (Face f : faces) {
            if (!f.family.equalsIgnoreCase(family)) continue;
            int s = (f.bold == bold ? 2 : 0) + (f.italic == italic ? 1 : 0);
            if (s > score) { best = f; score = s; }
        }
        // Like Windows, a mod may also ask for the full name: "AngryBirds Regular".
        if (best == null) for (Face f : faces) if (family.equalsIgnoreCase(f.full)) return f;
        return best;
    }

    /** size > 0 is the em height, size < 0 the full cell height. box = advance, height, ink left/top/width/height, authored. */
    @SuppressWarnings("unused") // JNI
    byte[] draw(String family, int size, boolean bold, boolean italic, String text, int[] box) {
        Face face = find(family, bold, italic);
        boolean fakeBold = bold && (face == null || !face.bold), slant = italic && (face == null || !face.italic);
        paint.setTypeface(face != null ? face.type : Typeface.create("sans-serif-condensed", bold ? Typeface.BOLD : Typeface.NORMAL));
        paint.setFakeBoldText(face != null && fakeBold);
        paint.setTextSkewX(slant ? -0.2f : 0f);
        float ascent, descent;
        if (face != null && face.ascent > 0) {
            ascent = face.ascent;
            descent = face.descent;
        } else {
            paint.setTextSize(100);
            ascent = -paint.ascent() / 100;
            descent = paint.descent() / 100;
        }
        float em = size > 0 ? size : -size / (ascent + descent);
        paint.setTextSize(em);
        int up = Math.round(em * ascent), height = up + Math.round(em * descent);
        box[0] = Math.round(paint.measureText(text));
        box[1] = height;
        box[6] = face != null ? 1 : 0;
        paint.getTextBounds(text, 0, text.length(), ink);
        if (ink.isEmpty()) return null;
        ink.inset(-1, -1);
        int w = Math.min(ink.width(), 1600), h = Math.min(ink.height(), 400);
        Bitmap mask = Bitmap.createBitmap(w, h, Bitmap.Config.ALPHA_8);
        canvas.setBitmap(mask);
        canvas.drawText(text, -ink.left, -ink.top, paint);
        canvas.setBitmap(null);
        int stride = mask.getRowBytes();
        byte[] rows = new byte[stride * h];
        mask.copyPixelsToBuffer(ByteBuffer.wrap(rows));
        mask.recycle();
        if (stride != w) for (int y = 1; y < h; y++) System.arraycopy(rows, y * stride, rows, y * w, w);
        box[2] = ink.left;
        box[3] = up + ink.top;
        box[4] = w;
        box[5] = h;
        return rows;
    }
}

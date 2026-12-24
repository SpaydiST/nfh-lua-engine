package org.nfh.player;

import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;

import java.io.IOException;
import java.io.InputStream;
import java.util.HashMap;

/** Pictures converted at build time. A build without game assets simply has none. */
final class Art {
    private final AssetManager assets;
    private final HashMap<String, Bitmap> cache = new HashMap<>();

    Art(AssetManager assets) {
        this.assets = assets;
    }

    /** The picture, or null when the build has no such asset (draw a placeholder then). */
    Bitmap get(String name) {
        if (cache.containsKey(name)) return cache.get(name);
        Bitmap b = null;
        try (InputStream in = assets.open("art/" + name + ".webp")) {
            b = BitmapFactory.decodeStream(in);
        } catch (IOException e) {
            // placeholder build
        }
        cache.put(name, b);
        return b;
    }

    void release() {
        for (Bitmap b : cache.values()) if (b != null) b.recycle();
        cache.clear();
    }
}

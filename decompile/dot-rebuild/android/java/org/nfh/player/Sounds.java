package org.nfh.player;

import android.content.Context;
import android.content.res.AssetFileDescriptor;
import android.media.AudioAttributes;
import android.media.SoundPool;

import java.io.IOException;
import java.util.HashMap;

/** Short interface sounds. Missing assets are silent. */
final class Sounds {
    static final String HOVER = "but_hover1", SELECT = "select_button", ERROR = "error";
    private static final String[] NAMES = {HOVER, SELECT, ERROR, "na_fart1", "na_hmpf1",
            "na_aaa_hurt1", "na_aaa_hurt3", "na_aaa_hurt4", "na_swish1", "na_kill_hits1"};

    private final Context context;
    private final SoundPool pool;
    private final HashMap<String, Integer> ids = new HashMap<>();

    Sounds(Context context) {
        this.context = context;
        pool = new SoundPool.Builder().setMaxStreams(4).setAudioAttributes(new AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_GAME)
                .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build()).build();
        for (String name : NAMES) {
            try (AssetFileDescriptor fd = context.getAssets().openFd("snd/" + name + ".wav")) {
                ids.put(name, pool.load(fd, 1));
            } catch (IOException e) {
                // placeholder build
            }
        }
    }

    void play(String name) {
        Integer id = ids.get(name);
        if (id != null && GameStore.prefs(context).getBoolean("sounds", true)) pool.play(id, 1, 1, 1, 0, 1);
    }

    void pause() {
        pool.autoPause();
    }

    void release() {
        pool.release();
    }
}

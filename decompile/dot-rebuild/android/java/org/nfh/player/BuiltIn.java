package org.nfh.player;

import android.content.Context;
import android.content.SharedPreferences;
import android.content.res.AssetManager;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/** What the APK carries: the game in assets/game/ (--game) and mods in assets/mods/ID/ (--mod). */
final class BuiltIn {
    final String dir; // folder in GameStore
    final String asset; // folder in the APK
    final String name;

    private BuiltIn(String dir, String asset, String name) {
        this.dir = dir;
        this.asset = asset;
        this.name = name;
    }

    static boolean available(Context c) {
        try {
            c.getAssets().open("game/gamedata.bnd").close();
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    /** Lines of a small text file of the APK; none when there is no such file. */
    static List<String> lines(AssetManager assets, String path) {
        ArrayList<String> out = new ArrayList<>();
        try (BufferedReader in = new BufferedReader(new InputStreamReader(assets.open(path), StandardCharsets.UTF_8))) {
            for (String s; (s = in.readLine()) != null; ) if (!s.trim().isEmpty()) out.add(s.trim());
        } catch (IOException e) {
            out.clear();
        }
        return out;
    }

    /** The original first, then the mods in the order of their ids. */
    static List<BuiltIn> all(Context c) {
        ArrayList<BuiltIn> out = new ArrayList<>();
        if (available(c)) out.add(new BuiltIn(GameStore.BUILT_IN, "game", c.getString(R.string.builtin_name)));
        try {
            String[] ids = c.getAssets().list("mods");
            if (ids == null) return out;
            Arrays.sort(ids);
            for (String id : ids) {
                List<String> name = lines(c.getAssets(), "mods/" + id + "/name.txt");
                if (!name.isEmpty()) out.add(new BuiltIn(GameStore.BUILT_IN + "_" + id, "mods/" + id, name.get(0)));
            }
        } catch (IOException e) {
            android.util.Log.w("nfh", "mods", e);
        }
        return out;
    }

    private String key() {
        return dir.equals(GameStore.BUILT_IN) ? "builtInOffered" : "offered_" + dir;
    }

    /** Not to be installed on its own again. */
    void settle(Context c) {
        GameStore.prefs(c).edit().putBoolean(key(), true).apply();
    }

    static List<BuiltIn> missing(Context c) {
        ArrayList<BuiltIn> out = new ArrayList<>();
        for (BuiltIn b : all(c)) if (!GameStore.installed(c, b.dir)) out.add(b);
        return out;
    }

    /** The next one to install without being asked, or null. */
    static BuiltIn pending(Context c) {
        SharedPreferences p = GameStore.prefs(c);
        for (BuiltIn b : missing(c)) if (!p.getBoolean(b.key(), false)) return b;
        return null;
    }

    static void settleAll(Context c) {
        for (BuiltIn b : all(c)) b.settle(c);
    }

    /** Asks for everything that is not there, also what was deleted. */
    static void wantMissing(Context c) {
        SharedPreferences.Editor e = GameStore.prefs(c).edit();
        for (BuiltIn b : missing(c)) e.remove(b.key());
        e.apply();
    }
}

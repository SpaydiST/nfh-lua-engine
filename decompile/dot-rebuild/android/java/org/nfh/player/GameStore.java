package org.nfh.player;

import android.content.Context;
import android.content.SharedPreferences;
import android.util.Log;

import org.json.JSONException;
import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.UUID;

/**
 * games/<id>/{game.json, data/, profile/}. A game exists when both game.json and data/ do.
 * A folder with only profile/ and name.txt holds the saves of a deleted game.
 */
final class GameStore {
    private static final String TAG = "nfh";

    static final class Game {
        String id, name, kind;
        long date, size;
        File dir;
        File data() { return new File(dir, "data"); }
        File profile() { return new File(dir, "profile"); }
    }

    private GameStore() {}

    static SharedPreferences prefs(Context c) {
        return c.getSharedPreferences("player", Context.MODE_PRIVATE);
    }

    /** Folder of the game that comes with the APK, and prefix of its mods; other imports never use them. */
    static final String BUILT_IN = "builtin";

    static boolean installed(Context c, String dir) {
        return new File(root(c), dir + "/game.json").isFile();
    }

    static File root(Context c) {
        return new File(c.getFilesDir(), "games");
    }

    private static File[] dirs(Context c) {
        File[] d = root(c).listFiles();
        return d == null ? new File[0] : d;
    }

    static List<Game> list(Context c) {
        ArrayList<Game> out = new ArrayList<>();
        for (File dir : dirs(c)) {
            Game g = read(dir);
            if (g != null) out.add(g);
        }
        Collections.sort(out, new Comparator<Game>() {
            @Override public int compare(Game a, Game b) { return Long.compare(a.date, b.date); }
        });
        return out;
    }

    private static Game read(File dir) {
        File json = new File(dir, "game.json");
        if (!json.isFile() || !new File(dir, "data/gamedata.bnd").isFile()) return null;
        try {
            JSONObject o = new JSONObject(readText(json));
            Game g = new Game();
            g.id = dir.getName();
            g.dir = dir;
            g.name = o.optString("name", g.id);
            g.kind = o.optString("kind", "game");
            g.date = o.optLong("date");
            g.size = o.optLong("size");
            return g;
        } catch (IOException | JSONException e) {
            Log.w(TAG, "bad game.json in " + dir, e);
            return null;
        }
    }

    /** The last played game, else the oldest one, else null. */
    static Game current(Context c) {
        List<Game> all = list(c);
        String last = prefs(c).getString("lastGame", "");
        for (Game g : all) if (g.id.equals(last)) return g;
        return all.isEmpty() ? null : all.get(0);
    }

    static void write(File dir, String name, String kind, long date, long size) throws IOException {
        try {
            JSONObject o = new JSONObject();
            o.put("id", dir.getName());
            o.put("name", name);
            o.put("kind", kind);
            o.put("date", date);
            o.put("size", size);
            File tmp = new File(dir, "game.json.tmp");
            writeText(tmp, o.toString());
            if (!tmp.renameTo(new File(dir, "game.json"))) throw new IOException("game.json");
        } catch (JSONException e) {
            throw new IOException(e.getMessage());
        }
    }

    static void rename(Game g, String name) {
        try {
            write(g.dir, name, g.kind, g.date, g.size);
            g.name = name;
        } catch (IOException e) {
            Log.w(TAG, "rename failed", e);
        }
    }

    static void delete(Game g, boolean saves) {
        File json = new File(g.dir, "game.json");
        if (!saves) {
            try {
                writeText(new File(g.dir, "name.txt"), g.name);
            } catch (IOException e) {
                Log.w(TAG, "name.txt", e);
            }
        }
        json.delete(); // from here on the game is gone, even if we are killed
        File trash = new File(g.dir, "data.del");
        deleteTree(g.data().renameTo(trash) ? trash : g.data());
        if (saves) deleteTree(g.dir);
    }

    /** Folder for a new game: the saves of a deleted game with the same name are taken over. */
    static File newDir(Context c, String name) {
        for (File dir : dirs(c)) {
            File kept = new File(dir, "name.txt");
            if (dir.getName().startsWith(BUILT_IN) || new File(dir, "game.json").exists() || !kept.isFile()) continue;
            try {
                if (readText(kept).equals(name)) return dir;
            } catch (IOException e) {
                Log.w(TAG, "name.txt", e);
            }
        }
        return new File(root(c), UUID.randomUUID().toString().substring(0, 8));
    }

    /** Removes what an interrupted import or delete left. Only call while no import runs. */
    static void cleanup(Context c) {
        for (File dir : dirs(c)) {
            deleteTree(new File(dir, "data.tmp"));
            deleteTree(new File(dir, "data.del"));
            new File(dir, "game.json.tmp").delete();
            boolean data = new File(dir, "data").isDirectory();
            File json = new File(dir, "game.json");
            if (json.exists() && !data) json.delete();
            if (!json.exists()) {
                deleteTree(new File(dir, "data"));
                if (!new File(dir, "name.txt").isFile()) {
                    File profile = new File(dir, "profile");
                    profile.delete(); // only succeeds when empty
                    dir.delete();
                }
            }
        }
    }

    static void deleteTree(File f) {
        File[] children = f.listFiles();
        if (children != null) for (File c : children) deleteTree(c);
        f.delete();
    }

    private static String readText(File f) throws IOException {
        try (InputStream in = new FileInputStream(f)) {
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] b = new byte[1024];
            for (int n; (n = in.read(b)) > 0 && out.size() < 65536; ) out.write(b, 0, n);
            return out.toString("UTF-8");
        }
    }

    private static void writeText(File f, String s) throws IOException {
        try (OutputStream out = new FileOutputStream(f)) {
            out.write(s.getBytes("UTF-8"));
        }
    }
}

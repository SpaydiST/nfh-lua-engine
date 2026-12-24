package org.nfh.player;

import android.content.ContentResolver;
import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.provider.OpenableColumns;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.Charset;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Locale;
import java.util.zip.ZipEntry;
import java.util.zip.ZipException;
import java.util.zip.ZipInputStream;

/**
 * Copies a game into app storage on its own thread. Lives as long as the process and holds only
 * the application context, so rotating or leaving the activity does not disturb it.
 */
final class Importer {
    static final int IDLE = 0, SEARCHING = 1, COPYING = 2, CHECKING = 3, DONE = 4, FAILED = 5, NFH2 = 6, CANCELLED = 7;

    interface Listener { void onImportChanged(); }

    private static Importer instance;

    static synchronized Importer get(Context c) {
        if (instance == null) instance = new Importer(c.getApplicationContext());
        return instance;
    }

    private final Context context;
    private final Handler main = new Handler(Looper.getMainLooper());
    private final Runnable notifier = new Runnable() {
        @Override public void run() {
            if (listener != null) listener.onImportChanged();
        }
    };
    private Listener listener; // main thread only

    volatile int state = IDLE;
    volatile long done, total; // total is 0 when unknown
    volatile int errorText; // string resource, for FAILED
    volatile Object errorArg;
    volatile String gameName;
    volatile boolean noSound;
    volatile BuiltIn builtIn; // what the APK carries, when the running or last import is of that
    private volatile boolean cancel;
    private long lastNotify;

    private Importer(Context c) {
        context = c;
    }

    boolean busy() {
        int s = state;
        return s == SEARCHING || s == COPYING || s == CHECKING;
    }

    void setListener(Listener l) {
        listener = l;
    }

    void cancel() {
        cancel = true;
    }

    /** Forgets a finished result once it has been shown. */
    void acknowledge() {
        if (!busy()) state = IDLE;
    }

    void start(Uri uri, boolean zip) {
        begin(uri, zip);
    }

    /** Installs a game that comes with the APK. */
    void startBuiltIn(BuiltIn which) {
        if (busy()) return;
        builtIn = which;
        begin(null, false);
    }

    private void begin(final Uri uri, final boolean zip) {
        if (busy()) return;
        if (uri != null) builtIn = null;
        cancel = false;
        done = total = 0;
        noSound = false;
        gameName = "";
        state = SEARCHING;
        if (uri != null) {
            try {
                context.getContentResolver().takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
            } catch (SecurityException e) {
                Log.i("nfh", "no persistable grant");
            }
        }
        new Thread("import") {
            @Override public void run() {
                android.os.Process.setThreadPriority(android.os.Process.THREAD_PRIORITY_BACKGROUND);
                runImport(uri, zip);
            }
        }.start();
        post(true);
    }

    private static final class Failure extends Exception {
        final int text;
        final Object arg;
        Failure(int text, Object arg) {
            this.text = text;
            this.arg = arg;
        }
        Failure(int text) { this(text, null); }
    }

    private static final class Cancelled extends Exception {}
    private static final class SecondPart extends Exception {}

    private void runImport(Uri uri, boolean zip) {
        File dir = null, tmp = null;
        boolean ok = false;
        int result = FAILED;
        try {
            // Game archives are only opened, never extracted; zip imports check their own paths.
            if (Build.VERSION.SDK_INT >= 34) dalvik.system.ZipPathValidator.clearCallback();
            Source source = uri == null ? new AssetSource(builtIn) : zip ? new ZipSource(uri) : new TreeSource(uri);
            source.scan();
            gameName = source.name;
            dir = uri == null ? new File(GameStore.root(context), builtIn.dir)
                    : GameStore.newDir(context, source.name);
            tmp = new File(dir, "data.tmp");
            GameStore.deleteTree(tmp);
            if (!tmp.mkdirs()) throw new IOException("mkdir " + tmp);
            total = source.size;
            if (total > ImportRules.MAX_TOTAL) throw new Failure(R.string.err_too_big);
            long need = total + (32L << 20);
            if (dir.getUsableSpace() < need) throw new Failure(R.string.err_space, (int) (need >> 20));
            setState(COPYING);
            source.copy(tmp);
            setState(CHECKING);
            checkGameData(tmp);
            File gfx = new File(tmp, "gfxdata.bnd");
            if (!gfx.isFile()) throw new Failure(R.string.err_no_gfx);
            if (!ImportRules.isArchive(gfx)) throw new Failure(R.string.err_corrupt, gfx.getName());
            File low = new File(tmp, "sfxdata.bnd"), high = new File(tmp, "sfxdatahigh.bnd");
            if (low.isFile() && high.isFile()) ImportRules.soundToDrop(low, high).delete();
            noSound = !low.isFile() && !high.isFile();
            if (cancel) throw new Cancelled();
            String kind = new File(tmp, "modloader.bnd").isFile() ? "mod" : "game";
            // The built-in game does not take ИГРАТЬ away from a game the player added.
            boolean makeCurrent = uri != null || GameStore.list(context).isEmpty();
            GameStore.write(dir, source.name, kind, System.currentTimeMillis(), size(tmp));
            File data = new File(dir, "data");
            GameStore.deleteTree(data);
            if (!tmp.renameTo(data)) throw new IOException("rename " + data);
            new File(dir, "name.txt").delete();
            if (makeCurrent) GameStore.prefs(context).edit().putString("lastGame", dir.getName()).apply();
            ok = true;
            result = DONE;
        } catch (Cancelled e) {
            result = CANCELLED;
        } catch (SecondPart e) {
            result = NFH2;
        } catch (Failure e) {
            errorText = e.text;
            errorArg = e.arg;
        } catch (ZipException e) {
            Log.w("nfh", "import", e);
            errorText = R.string.err_corrupt;
            errorArg = "ZIP";
        } catch (IOException | RuntimeException e) {
            // RuntimeException: document providers throw all sorts of them.
            Log.w("nfh", "import", e);
            errorText = R.string.err_io;
            errorArg = String.valueOf(e.getMessage());
        } finally {
            if (!ok && dir != null) {
                if (tmp != null) GameStore.deleteTree(tmp);
                if (!new File(dir, "data").exists()) new File(dir, "game.json").delete();
                dir.delete(); // only succeeds when nothing else (saves) is in it
            }
            if (uri != null) {
                try {
                    context.getContentResolver().releasePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
                } catch (SecurityException e) {
                    Log.i("nfh", "nothing to release");
                }
            } else if (result != FAILED) {
                // Installed or cancelled: not on its own again. A failure or a kill retries at start.
                builtIn.settle(context);
            }
            state = result;
            post(true);
        }
    }

    private void checkGameData(File folder) throws Failure, SecondPart {
        File f = new File(folder, "gamedata.bnd");
        if (!f.isFile()) throw new Failure(R.string.err_no_gamedata);
        byte[] levels = ImportRules.levelData(f);
        if (levels == null) throw new Failure(R.string.err_corrupt, f.getName());
        if (ImportRules.isNfh2(levels)) throw new SecondPart();
    }

    private static long size(File f) {
        File[] children = f.listFiles();
        if (children == null) return f.length();
        long n = 0;
        for (File c : children) n += size(c);
        return n;
    }

    private void setState(int s) {
        state = s;
        post(true);
    }

    private void post(boolean force) {
        long now = SystemClock.uptimeMillis();
        if (!force && now - lastNotify < 100) return;
        lastNotify = now;
        main.removeCallbacks(notifier);
        main.post(notifier);
    }

    private final byte[] buffer = new byte[256 * 1024];

    /** Copies in to out; counts into done and enforces the 2 GB limit on the real bytes. */
    private void pump(InputStream in, OutputStream out) throws IOException, Failure, Cancelled {
        for (int n; (n = in.read(buffer)) >= 0; ) {
            if (cancel) throw new Cancelled();
            done += n;
            if (done > ImportRules.MAX_TOTAL) throw new Failure(R.string.err_too_big);
            if (out != null) out.write(buffer, 0, n);
            post(false);
        }
    }

    private void save(InputStream in, File target) throws IOException, Failure, Cancelled {
        File parent = target.getParentFile();
        if (!parent.isDirectory() && !parent.mkdirs()) throw new IOException("mkdir " + parent);
        try (OutputStream out = new FileOutputStream(target)) {
            pump(in, out);
        }
    }

    private abstract static class Source {
        String name = "NFH";
        long size;
        abstract void scan() throws IOException, Failure, Cancelled;
        abstract void copy(File to) throws IOException, Failure, Cancelled, SecondPart;
    }

    private final class AssetSource extends Source {
        private final BuiltIn from;
        private final List<String[]> files = new ArrayList<>(); // path in the APK, name in the data folder

        AssetSource(BuiltIn from) { this.from = from; }

        private void want(String asset, String path) throws IOException {
            String target = ImportRules.storedName(path);
            if (target == null) return;
            files.add(target.equals("gamedata.bnd") ? 0 : files.size(), new String[]{asset, target});
            try (android.content.res.AssetFileDescriptor fd = context.getAssets().openFd(asset)) {
                size += fd.getLength();
            }
        }

        @Override void scan() throws IOException {
            android.content.res.AssetManager assets = context.getAssets();
            for (String folder : new String[]{"", "cursor/"}) {
                String[] names = assets.list(folder.isEmpty() ? from.asset : from.asset + "/cursor");
                for (String n : names == null ? new String[0] : names)
                    want(from.asset + "/" + folder + n, folder + n);
            }
            // Files that another game of the APK already carries: "sfxdata.bnd=mods/x/sfxdata.bnd".
            for (String line : BuiltIn.lines(assets, from.asset + "/shared.txt")) {
                int cut = line.indexOf('=');
                if (cut > 0) want(line.substring(cut + 1), line.substring(0, cut));
            }
            name = from.name;
        }

        @Override void copy(File to) throws IOException, Failure, Cancelled, SecondPart {
            for (String[] file : files) {
                try (InputStream in = context.getAssets().open(file[0])) {
                    save(in, new File(to, file[1]));
                }
                if (file[1].equals("gamedata.bnd")) checkGameData(to);
            }
        }
    }

    private static final class Doc {
        final String id, name;
        final boolean folder;
        final long size;
        Doc(String id, String name, boolean folder, long size) {
            this.id = id;
            this.name = name;
            this.folder = folder;
            this.size = size;
        }
    }

    private static final class Wanted {
        final Doc doc;
        final String target;
        Wanted(Doc doc, String target) {
            this.doc = doc;
            this.target = target;
        }
    }

    private final class TreeSource extends Source implements ImportRules.Tree<Doc> {
        private final Uri tree;
        private final List<Wanted> wanted = new ArrayList<>();

        TreeSource(Uri tree) { this.tree = tree; }

        @Override public List<Doc> children(Doc folder) throws IOException {
            if (cancel) throw new IOException("cancelled");
            Uri uri = DocumentsContract.buildChildDocumentsUriUsingTree(tree, folder.id);
            ArrayList<Doc> out = new ArrayList<>();
            String[] columns = {Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME,
                    Document.COLUMN_MIME_TYPE, Document.COLUMN_SIZE};
            try (Cursor c = context.getContentResolver().query(uri, columns, null, null, null)) {
                if (c == null) throw new IOException("cannot list " + folder.name);
                while (c.moveToNext()) {
                    String n = c.getString(1);
                    if (n == null) continue;
                    out.add(new Doc(c.getString(0), n, Document.MIME_TYPE_DIR.equals(c.getString(2)), c.getLong(3)));
                }
            }
            return out;
        }

        @Override public boolean isFolder(Doc d) { return d.folder; }
        @Override public String name(Doc d) { return d.name; }

        @Override void scan() throws IOException, Failure, Cancelled {
            String rootId = DocumentsContract.getTreeDocumentId(tree);
            ImportRules.Found<Doc> found;
            try {
                found = ImportRules.findData(this, new Doc(rootId, "", true, 0));
            } catch (IOException e) {
                if (cancel) throw new Cancelled();
                throw e;
            }
            if (cancel) throw new Cancelled();
            if (found == null) throw new Failure(R.string.err_no_gamedata);
            ArrayList<String> segments = new ArrayList<>(Arrays.asList(rootId.split("[:/]")));
            segments.addAll(found.path);
            name = ImportRules.suggestName(segments, "NFH");
            for (Doc d : found.files) {
                if (d.folder) {
                    if (!d.name.equalsIgnoreCase("cursor")) continue;
                    for (Doc c : children(d)) if (!c.folder) add(c, ImportRules.storedName("cursor/" + c.name));
                } else {
                    add(d, ImportRules.storedName(d.name));
                }
            }
        }

        private void add(Doc d, String target) {
            if (target == null) return;
            // gamedata.bnd goes first so that part 2 is recognised before anything large is copied.
            wanted.add(target.equals("gamedata.bnd") ? 0 : wanted.size(), new Wanted(d, target));
            size += Math.max(0, d.size);
        }

        @Override void copy(File to) throws IOException, Failure, Cancelled, SecondPart {
            ContentResolver resolver = context.getContentResolver();
            for (Wanted w : wanted) {
                Uri uri = DocumentsContract.buildDocumentUriUsingTree(tree, w.doc.id);
                try (InputStream in = resolver.openInputStream(uri)) {
                    if (in == null) throw new IOException(w.doc.name);
                    save(in, new File(to, w.target));
                }
                if (w.target.equals("gamedata.bnd")) checkGameData(to);
            }
        }
    }

    /** Two passes over the stream: find the data folder, then extract only the wanted names. */
    private final class ZipSource extends Source {
        private final Uri uri;
        private String prefix;

        ZipSource(Uri uri) { this.uri = uri; }

        private ZipInputStream open() throws IOException {
            InputStream in = context.getContentResolver().openInputStream(uri);
            if (in == null) throw new IOException("cannot open archive");
            // ISO-8859-1 decodes any byte, so old Russian zips do not throw; wanted names are ASCII.
            return new ZipInputStream(in, Charset.forName("ISO-8859-1"));
        }

        private String displayName() {
            try (Cursor c = context.getContentResolver().query(uri, new String[]{OpenableColumns.DISPLAY_NAME}, null, null, null)) {
                if (c != null && c.moveToFirst()) return c.getString(0);
            }
            return null;
        }

        @Override void scan() throws IOException, Failure, Cancelled {
            try (InputStream in = context.getContentResolver().openInputStream(uri)) {
                byte[] start = new byte[4];
                if (in != null && ImportRules.isOtherArchive(start, in.read(start))) throw new Failure(R.string.err_rar);
            }
            String file = displayName();
            if (file != null && file.toLowerCase(Locale.ROOT).endsWith(".zip")) file = file.substring(0, file.length() - 4);
            int best = Integer.MAX_VALUE;
            ArrayList<String> names = new ArrayList<>();
            ArrayList<Long> sizes = new ArrayList<>();
            try (ZipInputStream zip = open()) {
                for (ZipEntry e; (e = zip.getNextEntry()) != null; ) {
                    if (cancel) throw new Cancelled();
                    String[] p = ImportRules.zipSegments(e.getName());
                    if (p == null) throw new Failure(R.string.err_unsafe);
                    long before = done;
                    pump(zip, null); // real sizes, and the 2 GB limit for the whole archive
                    if (e.isDirectory()) continue;
                    StringBuilder path = new StringBuilder(p[0]);
                    for (int i = 1; i < p.length; i++) path.append('/').append(p[i]);
                    names.add(path.toString());
                    sizes.add(done - before);
                    if (p[p.length - 1].equalsIgnoreCase("gamedata.bnd") && p.length - 1 <= ImportRules.MAX_DEPTH + 1
                            && p.length - 1 < best) {
                        best = p.length - 1;
                        prefix = path.substring(0, path.length() - p[p.length - 1].length());
                    }
                }
            }
            done = 0;
            if (prefix == null) throw new Failure(R.string.err_no_gamedata);
            ArrayList<String> segments = new ArrayList<>();
            if (file != null) segments.add(file);
            name = ImportRules.suggestName(segments, "NFH");
            for (int i = 0; i < names.size(); i++)
                if (target(names.get(i)) != null) size += sizes.get(i);
        }

        private String target(String path) {
            return path.startsWith(prefix) ? ImportRules.storedName(path.substring(prefix.length())) : null;
        }

        @Override void copy(File to) throws IOException, Failure, Cancelled, SecondPart {
            try (ZipInputStream zip = open()) {
                for (ZipEntry e; (e = zip.getNextEntry()) != null; ) {
                    if (cancel) throw new Cancelled();
                    String[] p = ImportRules.zipSegments(e.getName());
                    if (p == null) throw new Failure(R.string.err_unsafe);
                    if (e.isDirectory()) continue;
                    StringBuilder path = new StringBuilder(p[0]);
                    for (int i = 1; i < p.length; i++) path.append('/').append(p[i]);
                    String target = target(path.toString());
                    if (target == null) continue;
                    save(zip, new File(to, target));
                    if (target.equals("gamedata.bnd")) checkGameData(to);
                }
            }
        }
    }
}

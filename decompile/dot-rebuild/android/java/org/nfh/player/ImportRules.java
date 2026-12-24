package org.nfh.player;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.nio.charset.Charset;
import java.util.ArrayList;
import java.util.Enumeration;
import java.util.List;
import java.util.Locale;
import java.util.regex.Pattern;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

/** Import logic with no Android dependencies (see android/tests). */
final class ImportRules {
    static final long MAX_TOTAL = 2L << 30;
    static final int MAX_DEPTH = 4;
    private static final int MAX_FOLDERS = 4000;
    private static final int MAX_LEVELDATA = 4 << 20;

    private ImportRules() {}

    /** A folder tree: a SAF document tree on the phone, plain files in the PC test. */
    interface Tree<T> {
        List<T> children(T folder) throws IOException;
        boolean isFolder(T node);
        String name(T node);
    }

    static final class Found<T> {
        final T folder;
        final List<T> files;
        final List<String> path; // names below the searched root
        Found(T folder, List<T> files, List<String> path) {
            this.folder = folder;
            this.files = files;
            this.path = path;
        }
    }

    /** Breadth first, at most MAX_DEPTH folders below root, first folder holding gamedata.bnd. */
    static <T> Found<T> findData(Tree<T> tree, T root) throws IOException {
        ArrayList<T> level = new ArrayList<>();
        ArrayList<List<String>> paths = new ArrayList<>();
        level.add(root);
        paths.add(new ArrayList<String>());
        int visited = 0;
        for (int depth = 0; depth <= MAX_DEPTH && !level.isEmpty(); depth++) {
            ArrayList<T> next = new ArrayList<>();
            ArrayList<List<String>> nextPaths = new ArrayList<>();
            for (int i = 0; i < level.size(); i++) {
                if (++visited > MAX_FOLDERS) return null;
                List<T> children = tree.children(level.get(i));
                for (T c : children) {
                    if (!tree.isFolder(c) && "gamedata.bnd".equalsIgnoreCase(tree.name(c)))
                        return new Found<>(level.get(i), children, paths.get(i));
                }
                for (T c : children) {
                    if (!tree.isFolder(c)) continue;
                    ArrayList<String> p = new ArrayList<>(paths.get(i));
                    p.add(tree.name(c));
                    next.add(c);
                    nextPaths.add(p);
                }
            }
            level = next;
            paths = nextPaths;
        }
        return null;
    }

    static boolean safeSegment(String s) {
        if (s == null || s.isEmpty() || s.length() > 120 || s.equals(".") || s.equals("..")) return false;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c < 32 || c == '/' || c == '\\' || c == ':') return false;
        }
        return true;
    }

    /** Segments of a zip entry name, or null when the name could leave the target folder. */
    static String[] zipSegments(String name) {
        if (name == null) return null;
        String n = name.replace('\\', '/');
        if (n.endsWith("/")) n = n.substring(0, n.length() - 1);
        if (n.isEmpty() || n.startsWith("/")) return null;
        String[] parts = n.split("/", -1);
        for (String p : parts) if (!safeSegment(p)) return null;
        return parts;
    }

    /**
     * Name under which a file of the data folder is stored, or null when it is not wanted.
     * relative is "name" or "cursor/name". Android storage is case sensitive and the engine asks
     * for lowercase archive and xml names; fonts keep their name (TextPainter ignores case).
     */
    static String storedName(String relative) {
        if (relative == null) return null;
        String[] p = relative.split("/", -1);
        for (String s : p) if (!safeSegment(s)) return null;
        String low = relative.toLowerCase(Locale.ROOT);
        if (p.length == 2) return p[0].equalsIgnoreCase("cursor") ? low : null;
        if (p.length != 1) return null;
        switch (low) {
            case "gamedata.bnd":
            case "gfxdata.bnd":
            case "sfxdata.bnd":
            case "sfxdatahigh.bnd":
            case "modloader.bnd":
            case "game.xml":
            case "fonts.xml":
                return low;
            default:
                if (low.endsWith(".ttf") || low.endsWith(".otf")) return relative;
                return low.endsWith(".xml") ? low : null;
        }
    }

    /** Folder name a game is shown under: the deepest one that says something. */
    static String suggestName(List<String> segments, String fallback) {
        for (int i = segments.size() - 1; i >= 0; i--) {
            String s = segments.get(i).trim();
            String low = s.toLowerCase(Locale.ROOT);
            if (!s.isEmpty() && !low.equals("data") && !low.equals("bin") && !low.equals("build")
                    && !low.equals("primary") && !low.equals("bin84"))
                return s.length() > 40 ? s.substring(0, 40) : s;
        }
        return fallback;
    }

    /** Mods are often shared as RAR or 7z, which the launcher cannot open. */
    static boolean isOtherArchive(byte[] start, int length) {
        return length >= 4 && ((start[0] == 'R' && start[1] == 'a' && start[2] == 'r' && start[3] == '!')
                || (start[0] == '7' && start[1] == 'z' && start[2] == (byte) 0xbc && start[3] == (byte) 0xaf));
    }

    static boolean hasZipMagic(File f) throws IOException {
        try (InputStream in = new FileInputStream(f)) {
            return in.read() == 'P' && in.read() == 'K';
        }
    }

    /** True when the file is a readable ZIP archive. */
    static boolean isArchive(File f) {
        try {
            if (!hasZipMagic(f)) return false;
            try (ZipFile z = new ZipFile(f, Charset.forName("ISO-8859-1"))) {
                return z.size() > 0;
            }
        } catch (IOException | IllegalArgumentException e) {
            return false;
        }
    }

    /** Of the two sound archives the fuller one; mods ship a stub beside it. The standard one when equal. */
    static File soundToDrop(File standard, File high) {
        return files(high) > files(standard) ? standard : high;
    }

    private static int files(File archive) {
        if (!isArchive(archive)) return 0;
        try (ZipFile z = new ZipFile(archive, Charset.forName("ISO-8859-1"))) {
            return z.size();
        } catch (IOException | IllegalArgumentException e) {
            return 0;
        }
    }

    /** The shallowest leveldata.xml of gamedata.bnd, or null when the archive is no game data. */
    static byte[] levelData(File gamedata) {
        if (!isArchive(gamedata)) return null;
        try (ZipFile z = new ZipFile(gamedata, Charset.forName("ISO-8859-1"))) {
            ZipEntry best = null;
            int bestDepth = Integer.MAX_VALUE;
            for (Enumeration<? extends ZipEntry> e = z.entries(); e.hasMoreElements(); ) {
                ZipEntry entry = e.nextElement();
                String n = entry.getName().replace('\\', '/').toLowerCase(Locale.ROOT);
                if (!(n.equals("leveldata.xml") || n.endsWith("/leveldata.xml"))) continue;
                int depth = n.length() - n.replace("/", "").length();
                if (depth < bestDepth) {
                    best = entry;
                    bestDepth = depth;
                }
            }
            if (best == null) return null;
            try (InputStream in = z.getInputStream(best)) {
                ByteArrayOutputStream out = new ByteArrayOutputStream();
                byte[] b = new byte[8192];
                for (int n; (n = in.read(b)) > 0; ) {
                    if (out.size() + n > MAX_LEVELDATA) return null;
                    out.write(b, 0, n);
                }
                return out.toByteArray();
            }
        } catch (IOException | IllegalArgumentException e) {
            return null;
        }
    }

    private static final Pattern COMMENT = Pattern.compile("<!--.*?-->", Pattern.DOTALL);
    private static final Pattern COINS = Pattern.compile("<level\\s[^>]*\\bmincoins\\s*=");
    private static final Pattern QUOTA = Pattern.compile("<level\\s[^>]*\\bminquota\\s*=");

    /** NFH2 levels are passed with coins (mincoins), NFH1 levels with a rating quota (minquota). */
    static boolean isNfh2(byte[] leveldata) {
        String charset = "ISO-8859-1";
        if (leveldata.length >= 2 && ((leveldata[0] == -1 && leveldata[1] == -2)
                || (leveldata[0] == -2 && leveldata[1] == -1)))
            charset = "UTF-16";
        String text = COMMENT.matcher(new String(leveldata, Charset.forName(charset))).replaceAll("");
        return COINS.matcher(text).find() && !QUOTA.matcher(text).find();
    }
}

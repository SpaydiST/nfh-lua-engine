package org.nfh.player;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * PC test of ImportRules. Synthetic checks always run; every argument is a real folder, read only:
 * nfh1=DIR or nfh2=DIR names a folder that must be found below DIR and recognised as that part.
 */
public final class ImportRulesTest {
    private static int checks;

    private static void check(boolean ok, String what) {
        checks++;
        if (!ok) throw new AssertionError(what);
    }

    private static final ImportRules.Tree<File> FILES = new ImportRules.Tree<File>() {
        @Override public List<File> children(File f) throws IOException {
            File[] c = f.listFiles();
            return c == null ? new ArrayList<File>() : Arrays.asList(c);
        }
        @Override public boolean isFolder(File f) { return f.isDirectory(); }
        @Override public String name(File f) { return f.getName(); }
    };

    private static void zip(File target, int files) throws java.io.IOException {
        try (java.util.zip.ZipOutputStream out = new java.util.zip.ZipOutputStream(new java.io.FileOutputStream(target))) {
            for (int i = 0; i < files; i++) out.putNextEntry(new java.util.zip.ZipEntry(i + ".wav"));
        }
    }

    public static void main(String[] args) throws IOException {
        for (String bad : new String[]{"../a", "a/../b", "/abs", "a//b", "..", "C:/x", "a\\..\\b", "", "./a", "a/\u0001"})
            check(ImportRules.zipSegments(bad) == null, "unsafe accepted: " + bad);
        check(ImportRules.zipSegments("game\\data\\gamedata.bnd").length == 3, "backslashes");
        check(ImportRules.isOtherArchive(new byte[]{'R', 'a', 'r', '!'}, 4), "rar");
        check(!ImportRules.isOtherArchive(new byte[]{'P', 'K', 3, 4}, 4) && !ImportRules.isOtherArchive(new byte[4], -1), "zip is not rar");
        check("Caesar.otf".equals(ImportRules.storedName("Caesar.otf")), "otf");
        check(ImportRules.zipSegments("game/data/").length == 2, "folder entry");

        check("acmesa.TTF".equals(ImportRules.storedName("acmesa.TTF")), "font keeps case");
        check("game.xml".equals(ImportRules.storedName("Game.XML")), "xml case");
        check("gamedata.bnd".equals(ImportRules.storedName("GameData.BND")), "bnd case");
        check("cursor/ghost.tga".equals(ImportRules.storedName("Cursor/Ghost.tga")), "cursor");
        check("extra.xml".equals(ImportRules.storedName("extra.xml")), "xml");
        for (String no : new String[]{"game.exe", "a.dll", "scripts/a.lua", "cursor/a/b.tga", "../a.xml",
                "gamedata.bnd.bak", "cursor/..", "ger-gamedata.bnd"})
            check(ImportRules.storedName(no) == null, "accepted: " + no);

        check(ImportRules.suggestName(Arrays.asList("primary", "Games", "NFH", "build", "data"), "x").equals("NFH"), "name");
        check(ImportRules.suggestName(Arrays.asList("primary", "data"), "x").equals("x"), "name fallback");

        check(ImportRules.isNfh2("<leveldata respawntime=\"60\"><level name=\"a\" mincoins=\"3\"/></leveldata>".getBytes()), "nfh2");
        check(!ImportRules.isNfh2("<leveldata><level name=\"a\" minquota=\"3\"/></leveldata>".getBytes()), "nfh1");
        check(!ImportRules.isNfh2("<leveldata><!--<level mincoins=\"1\"/>--></leveldata>".getBytes()), "comment");
        check(ImportRules.isNfh2("<leveldata><level mincoins=\"1\"/></leveldata>".getBytes("UTF-16")), "utf16");

        check(Glyphs.clean("ИГРАТЬ 50%: A-1") == "ИГРАТЬ 50%: A-1", "no copy when nothing changes");
        check(Glyphs.clean("Ещё «ёж» — №…").equals("Еще \"еж\" - N..."), "glyphs");
        check(Flight.x(1000, 400, 0, Flight.HEAD, false, 100) == 1000
                && Flight.x(1000, 400, Flight.TIME, Flight.HEAD, false, 100) == 400, "flight ends on contact");
        check(Flight.x(1000, 400, Flight.TIME / 2, Flight.HEAD, false, 100) == 850, "accelerates");
        check(Flight.x(1000, 400, 2 * Flight.TIME, Flight.FEET, false, 100) == -800
                && Flight.x(1000, 400, 2 * Flight.TIME, Flight.HEAD, true, 100) == -800, "flies on");
        check(Math.abs(Flight.x(1000, 400, Flight.TIME + 5 * Flight.FRAME, Flight.HEAD, false, 100) - 270) < 0.1f
                && Math.abs(Flight.x(1000, 400, Flight.TIME + 3 * Flight.FRAME, Flight.BODY, false, 100) - 363) < 0.1f,
                "keeps to the neighbor");
        check(Flight.zone(38, 30, 50) == Flight.HEAD && Flight.zone(61, 30, 50) == Flight.BODY
                && Flight.zone(72.5f, 30, 50) == Flight.FEET, "zones");
        check(Flight.clipDelay(3, 42) == Flight.TIME - 126 && Flight.clipDelay(99, 42) == 0, "clip delay");

        File low = File.createTempFile("low", ".bnd"), high = File.createTempFile("high", ".bnd");
        zip(low, 1);
        zip(high, 1);
        check(ImportRules.soundToDrop(low, high) == high, "equal packs keep the standard one");
        zip(high, 3);
        check(ImportRules.soundToDrop(low, high) == low, "a stub gives way to the full pack");
        check(low.delete() && high.delete(), "clean up");

        // Depth limit: four folders below the root are searched, the fifth is not.
        File tmp = java.nio.file.Files.createTempDirectory("rules").toFile();
        File deep = new File(tmp, "1/2/3/4");
        check(deep.mkdirs() && new File(deep, "GameData.bnd").createNewFile(), "setup");
        check(ImportRules.findData(FILES, tmp) != null, "depth 4");
        File deeper = new File(deep, "5");
        check(deeper.mkdir() && new File(deep, "GameData.bnd").renameTo(new File(deeper, "gamedata.bnd")), "setup 5");
        check(ImportRules.findData(FILES, tmp) == null, "depth 5");
        check(!ImportRules.isArchive(new File(deeper, "gamedata.bnd")), "empty file is no archive");
        for (File f = new File(deeper, "gamedata.bnd"); !f.equals(tmp.getParentFile()); f = f.getParentFile()) f.delete();

        for (String arg : args) {
            int eq = arg.indexOf('=');
            boolean second = arg.substring(0, eq).equals("nfh2");
            ImportRules.Found<File> found = ImportRules.findData(FILES, new File(arg.substring(eq + 1)));
            check(found != null, "no data below " + arg);
            byte[] levels = ImportRules.levelData(new File(found.folder, "gamedata.bnd"));
            check(levels != null, "no leveldata in " + found.folder);
            check(ImportRules.isNfh2(levels) == second, "wrong part: " + found.folder);
            check(ImportRules.isArchive(new File(found.folder, "gfxdata.bnd")), "gfx: " + found.folder);
            int wanted = 0;
            for (File f : found.files) if (ImportRules.storedName(f.getName()) != null) wanted++;
            System.out.println((second ? "nfh2 " : "nfh1 ") + found.folder + " (" + wanted + " files wanted)");
        }
        System.out.println("OK " + checks + " checks");
    }
}

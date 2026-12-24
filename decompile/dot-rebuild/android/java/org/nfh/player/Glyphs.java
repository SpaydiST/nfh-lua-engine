package org.nfh.player;

/** Characters the game's comic font lacks, replaced for drawing only (no Android imports). */
final class Glyphs {
    private Glyphs() {}

    /** Returns s itself when nothing has to change, so drawing allocates nothing for it. */
    static String clean(String s) {
        int i = 0;
        while (i < s.length() && replacement(s.charAt(i)) == null) i++;
        if (i == s.length()) return s;
        StringBuilder out = new StringBuilder(s.length() + 4).append(s, 0, i);
        for (; i < s.length(); i++) {
            String r = replacement(s.charAt(i));
            if (r == null) out.append(s.charAt(i));
            else out.append(r);
        }
        return out.toString();
    }

    private static String replacement(char c) {
        switch (c) {
            case 'ё': return "е";
            case 'Ё': return "Е";
            case '«':
            case '»': return "\"";
            case '–':
            case '—': return "-";
            case '…': return "...";
            case '№': return "N";
            default: return null;
        }
    }
}

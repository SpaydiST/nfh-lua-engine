package org.nfh.player;

/** A chosen menu label flying into the neighbor: timing and geometry (no Android imports). */
final class Flight {
    static final int TIME = 300; // take-off to contact, ms
    static final int AFTER = 300; // contact to the next screen
    static final int HEAD = 0, BODY = 1, FEET = 2;

    private Flight() {}

    /** Accelerates up to the contact point, then keeps that speed on to the left. */
    static float x(float start, float contact, long ms) {
        float way = start - contact;
        if (ms < TIME) {
            float p = (float) ms / TIME;
            return start - way * p * p;
        }
        return contact - 2 * way * (ms - TIME) / TIME;
    }

    /** Where a label at height y meets a figure spanning top .. top + height. */
    static int zone(float y, float top, float height) {
        float part = (y - top) / height;
        return part < 0.25f ? HEAD : part < 0.7f ? BODY : FEET;
    }

    /** When to start a hit clip so that its frame impactFrame shows at contact. */
    static long clipDelay(int impactFrame, int frameMs) {
        return Math.max(0, TIME - (long) impactFrame * frameMs);
    }
}

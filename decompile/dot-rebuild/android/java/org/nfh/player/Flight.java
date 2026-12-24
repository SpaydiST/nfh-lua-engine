package org.nfh.player;

/** A chosen menu label flying into the neighbor: timing and geometry (no Android imports). */
final class Flight {
    static final int TIME = 400; // take-off to contact, ms
    static final int AFTER = 750; // contact to the next screen: the hit has played out
    static final int FRAME = 42; // of the hit clips, ms
    static final int HEAD = 0, BODY = 1, FEET = 2;

    private Flight() {}

    // How far he has been knocked to the left in each frame from the contact on, measured on the
    // clips' pictures, in figure heights.
    private static final float[] HEAD_PUSH = {0, 0.22f, 0.53f, 0.89f, 1.30f, 1.74f};
    private static final float[] BODY_PUSH = {0, 0.05f, 0.37f, 0.72f, 1.10f, 1.48f};

    /**
     * Accelerates up to the contact point. A hit on the head or body then pushes him along: the
     * label keeps to his frames, never ahead of the one shown. Otherwise (thrown up by the feet, or
     * ducked) it flies on at the speed it has.
     */
    static float x(float start, float contact, long ms, int zone, boolean ducks, float figure) {
        float way = start - contact;
        if (ms < TIME) {
            float p = (float) ms / TIME;
            return start - way * p * p;
        }
        if (ducks || zone == FEET) return contact - 2 * way * (ms - TIME) / TIME;
        float[] push = zone == HEAD ? HEAD_PUSH : BODY_PUSH;
        float frame = Math.max(0, (float) (ms - TIME) / FRAME - 1);
        int last = push.length - 1, i = Math.min((int) frame, last - 1);
        return contact - figure * (push[i] + (push[i + 1] - push[i]) * (frame - i));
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

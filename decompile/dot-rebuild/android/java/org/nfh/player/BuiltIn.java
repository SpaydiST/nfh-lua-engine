package org.nfh.player;

import android.content.Context;

import java.io.IOException;

/** A build made with --game carries the game in assets/game/. */
final class BuiltIn {
    private BuiltIn() {}

    static boolean available(Context c) {
        try {
            c.getAssets().open("game/gamedata.bnd").close();
            return true;
        } catch (IOException e) {
            return false;
        }
    }
}

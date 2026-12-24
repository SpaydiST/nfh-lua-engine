package org.nfh.player;

import android.widget.EditText;

import java.util.ArrayList;
import java.util.List;

/** A hazard stripe panel over the current screen. */
final class Popup {
    static final int INFO = 0, ERROR = 1, INPUT = 2;

    final int style;
    final String title, message;
    final List<String> labels = new ArrayList<>();
    final List<Runnable> actions = new ArrayList<>();
    EditText input;
    /** Run by the back button; the popup is closed first. */
    Runnable onBack;

    Popup(int style, String title, String message) {
        this.style = style;
        this.title = title;
        this.message = message;
    }

    Popup button(String label, Runnable action) {
        labels.add(label);
        actions.add(action);
        return this;
    }
}

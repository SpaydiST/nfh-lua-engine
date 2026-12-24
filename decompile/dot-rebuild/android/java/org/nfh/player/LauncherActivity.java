package org.nfh.player;

import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.text.InputFilter;
import android.text.InputType;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.widget.EditText;
import android.widget.FrameLayout;

import java.io.File;

public class LauncherActivity extends Activity implements Importer.Listener {
    static final int MAIN = 0, GAMES = 1, SETTINGS = 2, IMPORT = 3, ABOUT = 4;
    private static final int PICK_FOLDER = 1, PICK_ZIP = 2;

    Art art;
    Sounds sounds;
    Neighbor neighbor;
    Importer importer;

    private FrameLayout frame;
    private ScreenView view;
    private int screen;
    private boolean started, busyShown, resultShown;
    private boolean launching; // until this activity has been left for the game

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        Window window = getWindow();
        if (Build.VERSION.SDK_INT >= 28) {
            WindowManager.LayoutParams lp = window.getAttributes();
            lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            window.setAttributes(lp);
        }
        art = new Art(getAssets());
        sounds = new Sounds(this);
        neighbor = new Neighbor(getAssets(), sounds);
        importer = Importer.get(this);
        // Only here, in the launcher process: the game process must never clean under an import.
        if (!importer.busy()) {
            GameStore.cleanup(this);
            BuiltIn.refresh(this);
        }
        frame = new FrameLayout(this);
        setContentView(frame);
        setVolumeControlStream(android.media.AudioManager.STREAM_MUSIC);
        immersive();
        if (state != null) neighbor.skipWalkIn();
        open(state == null ? MAIN : state.getInt("screen", MAIN));
        offerBuiltIn();
    }

    @Override protected void onSaveInstanceState(Bundle out) {
        super.onSaveInstanceState(out);
        out.putInt("screen", screen);
    }

    @Override protected void onStart() {
        super.onStart();
        started = true;
        importer.setListener(this);
        animate();
        if (view instanceof GamesView && view.popup() == null) ((GamesView) view).reload();
        onImportChanged();
    }

    @Override protected void onResume() {
        super.onResume();
        // Here, not in onStart: a game that dies before it is drawn only ever pauses the launcher.
        launching = false;
    }

    @Override protected void onStop() {
        started = false;
        view.cancelFlight(); // never start a game from the background
        importer.setListener(null);
        neighbor.stop();
        sounds.pause();
        super.onStop();
    }

    @Override protected void onDestroy() {
        neighbor.destroy();
        sounds.release();
        art.release();
        super.onDestroy();
    }

    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) immersive();
    }

    @SuppressWarnings("deprecation")
    void immersive() {
        Window window = getWindow();
        if (Build.VERSION.SDK_INT >= 30) {
            window.setDecorFitsSystemWindows(false);
            WindowInsetsController c = window.getInsetsController();
            if (c != null) {
                c.hide(WindowInsets.Type.systemBars());
                c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            }
        } else {
            window.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                    | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
        }
    }

    // Screens

    void open(int which) {
        if (view != null) {
            view.cancelFlight();
            view.closePopup();
        }
        screen = which;
        neighbor.stop();
        frame.removeAllViews();
        if (which == GAMES) view = new GamesView(this);
        else if (which == SETTINGS) view = new MenuView.Settings(this);
        else if (which == IMPORT) view = new MenuView.Import(this);
        else if (which == ABOUT) view = new AboutView(this);
        else view = new MenuView.Main(this);
        busyShown = importer.busy();
        resultShown = false;
        view.setOnApplyWindowInsetsListener(new View.OnApplyWindowInsetsListener() {
            @Override public WindowInsets onApplyWindowInsets(View v, WindowInsets insets) {
                if (Build.VERSION.SDK_INT >= 28) {
                    android.view.DisplayCutout cutout = insets.getDisplayCutout();
                    ((ScreenView) v).setInsets(cutout == null ? 0 : cutout.getSafeInsetLeft(),
                            cutout == null ? 0 : cutout.getSafeInsetTop(),
                            cutout == null ? 0 : cutout.getSafeInsetRight(),
                            cutout == null ? 0 : cutout.getSafeInsetBottom());
                }
                return insets;
            }
        });
        frame.addView(view);
        view.requestApplyInsets();
        view.setKeepScreenOn(busyShown);
        if (view instanceof GamesView) ((GamesView) view).reload();
        animate();
    }

    private void animate() {
        if (started && view instanceof MenuView) neighbor.start(view);
    }

    @Override @SuppressWarnings("deprecation") public void onBackPressed() {
        if (view.cancelFlight() || view.back()) return;
        if (screen == IMPORT && importer.busy()) moveTaskToBack(true);
        else if (screen != MAIN) open(MAIN);
        else super.onBackPressed();
    }

    @Override public boolean dispatchKeyEvent(KeyEvent e) {
        boolean typing = view.popup() != null && view.popup().input != null && view.popup().input.hasFocus();
        // A held button must not fire again and again; held directions may.
        int code = e.getKeyCode();
        boolean repeated = e.getRepeatCount() > 0 && (code == KeyEvent.KEYCODE_BUTTON_A
                || code == KeyEvent.KEYCODE_BUTTON_B || code == KeyEvent.KEYCODE_ENTER
                || code == KeyEvent.KEYCODE_DPAD_CENTER);
        if (!typing && e.getAction() == KeyEvent.ACTION_DOWN && (repeated || view.key(code))) return true;
        return super.dispatchKeyEvent(e);
    }

    // Import

    @Override public void onImportChanged() {
        int state = importer.state;
        if (state == Importer.IDLE) return;
        // From the one value read above: the worker may finish at any moment.
        boolean busy = state == Importer.SEARCHING || state == Importer.COPYING || state == Importer.CHECKING;
        // Progress and results both belong to the import screen, also after a recreation.
        if (screen != IMPORT) open(IMPORT);
        view.setKeepScreenOn(busy);
        if (busy != busyShown) {
            busyShown = busy;
            view.rebuild();
        }
        view.invalidate();
        if (busy || resultShown) return;
        resultShown = true;
        if (importer.builtIn != null && (state == Importer.CANCELLED
                || (state == Importer.FAILED && !importer.builtIn.dir.equals(GameStore.BUILT_IN))))
            BuiltIn.settleAll(this); // the add screen still offers them
        if (state == Importer.CANCELLED) {
            importer.acknowledge();
            resultShown = false;
            return;
        }
        if (state == Importer.DONE && importer.builtIn != null) {
            // No questions: back to the main menu, where ИГРАТЬ starts it.
            importer.acknowledge();
            resultShown = false;
            BuiltIn next = BuiltIn.pending(this);
            if (next != null) {
                importer.startBuiltIn(next);
                onImportChanged();
                return;
            }
            open(MAIN);
            return;
        }
        final Runnable done = new Runnable() {
            @Override public void run() {
                boolean added = importer.state == Importer.DONE;
                importer.acknowledge();
                resultShown = false;
                if (added) open(GAMES);
            }
        };
        Popup p;
        if (state == Importer.DONE) {
            String message = getString(R.string.done_text, importer.gameName);
            if (importer.noSound) message += " " + getString(R.string.warn_nosound);
            p = new Popup(Popup.INFO, getString(R.string.done_title), message);
        } else if (state == Importer.NFH2) {
            p = new Popup(Popup.INFO, getString(R.string.nfh2_title), getString(R.string.nfh2_text));
            sounds.play(Sounds.ERROR);
        } else {
            p = new Popup(Popup.ERROR, getString(R.string.error_title),
                    getString(importer.errorText, importer.errorArg));
            sounds.play(Sounds.ERROR);
        }
        p.button(getString(R.string.ok), done);
        p.onBack = done;
        view.show(p);
    }

    /** First start of a build that carries the game, also after an interrupted install. */
    private void offerBuiltIn() {
        if (importer.state != Importer.IDLE) return;
        BuiltIn next = BuiltIn.pending(this);
        if (next != null) importer.startBuiltIn(next);
    }

    void installBuiltIn() {
        resultShown = false;
        BuiltIn.wantMissing(this);
        BuiltIn next = BuiltIn.pending(this);
        if (next == null) return;
        importer.startBuiltIn(next);
        onImportChanged();
    }

    void pick(boolean zip) {
        Intent i;
        if (zip) {
            i = new Intent(Intent.ACTION_OPEN_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE).setType("*/*");
            i.putExtra(Intent.EXTRA_MIME_TYPES, new String[]{"application/zip",
                    "application/x-zip-compressed", "application/octet-stream",
                    // Not readable here, but the importer then says to unpack them.
                    "application/vnd.rar", "application/x-rar-compressed", "application/rar",
                    "application/x-7z-compressed"});
        } else {
            i = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
        }
        i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        try {
            startActivityForResult(i, zip ? PICK_ZIP : PICK_FOLDER);
        } catch (ActivityNotFoundException e) {
            message(Popup.ERROR, R.string.error_title, getString(R.string.err_no_picker));
        }
    }

    @Override protected void onActivityResult(int request, int result, Intent data) {
        Uri uri = data == null ? null : data.getData();
        if (result != RESULT_OK || uri == null || (request != PICK_FOLDER && request != PICK_ZIP)) return;
        if (screen != IMPORT) open(IMPORT);
        view.closePopup();
        resultShown = false;
        importer.start(uri, request == PICK_ZIP);
        onImportChanged();
    }

    // Games

    private void message(int style, int title, String message) {
        Popup p = new Popup(style, getString(title), message);
        p.button(getString(R.string.ok), null);
        view.show(p);
    }

    String version() {
        String version = "";
        try {
            version = getPackageManager().getPackageInfo(getPackageName(), 0).versionName;
        } catch (android.content.pm.PackageManager.NameNotFoundException e) {
            android.util.Log.w("nfh", e);
        }
        return version;
    }

    void openLink(String url) {
        try {
            startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse(url)));
        } catch (ActivityNotFoundException e) {
            // The panels write in capitals, which would spoil the address: hand it over instead.
            getSystemService(android.content.ClipboardManager.class)
                    .setPrimaryClip(android.content.ClipData.newPlainText("Discord", url));
            message(Popup.INFO, R.string.discord, getString(R.string.link_copied));
        }
    }

    void playCurrent() {
        GameStore.Game g = GameStore.current(this);
        if (g == null) open(IMPORT);
        else play(g);
    }

    void play(GameStore.Game g) {
        if (launching) return; // a second tap while the game process starts
        File profile = g.profile();
        if (!profile.isDirectory() && !profile.mkdirs()) {
            message(Popup.ERROR, R.string.error_title, getString(R.string.err_io, profile.getName()));
            return;
        }
        android.content.SharedPreferences p = GameStore.prefs(this);
        p.edit().putString("lastGame", g.id).apply();
        // By name: the game screen is built separately from the launcher.
        Intent i = new Intent().setClassName(this, "org.nfh.player.GameActivity")
                .putExtra("data", g.data().getAbsolutePath())
                .putExtra("profile", profile.getAbsolutePath())
                .putExtra("title", g.name)
                .putExtra("doubleTapMs", p.getInt("doubleTapMs", 300))
                .putExtra("stretch", p.getBoolean("stretch", false))
                .putExtra("hints", p.getBoolean("hints", true));
        i.addFlags(Intent.FLAG_ACTIVITY_SINGLE_TOP);
        try {
            startActivity(i);
            launching = true;
        } catch (ActivityNotFoundException e) {
            message(Popup.ERROR, R.string.error_title, getString(R.string.err_no_engine));
        }
    }

    void rename(final GameStore.Game g) {
        final EditText input = new EditText(this);
        input.setText(g.name);
        input.setSingleLine();
        input.setInputType(InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_CAP_SENTENCES);
        input.setImeOptions(EditorInfo.IME_FLAG_NO_EXTRACT_UI | EditorInfo.IME_ACTION_DONE);
        input.setFilters(new InputFilter[]{new InputFilter.LengthFilter(40)});
        input.setTextColor(0xFFFFFFFF);
        input.setGravity(Gravity.CENTER);
        input.setSelectAllOnFocus(true);
        Popup p = new Popup(Popup.INPUT, getString(R.string.rename_title), "");
        p.input = input;
        p.button(getString(R.string.ok), new Runnable() {
            @Override public void run() {
                String name = input.getText().toString().trim();
                if (!name.isEmpty()) GameStore.rename(g, name);
                ((GamesView) view).reload();
            }
        });
        p.button(getString(R.string.cancel), null);
        view.show(p);
        input.requestFocus();
        input.post(new Runnable() {
            @Override public void run() {
                getSystemService(InputMethodManager.class).showSoftInput(input, 0);
            }
        });
    }

    void delete(final GameStore.Game g) {
        Popup p = new Popup(Popup.ERROR, getString(R.string.delete_title), getString(R.string.delete_text, g.name));
        p.button(getString(R.string.no), null);
        p.button(getString(R.string.yes), new Runnable() {
            @Override public void run() {
                String[] saves = g.profile().list();
                if (saves == null || saves.length == 0) {
                    remove(g, true);
                    return;
                }
                Popup q = new Popup(Popup.ERROR, getString(R.string.saves_title), getString(R.string.saves_text, g.name));
                q.button(getString(R.string.saves_keep), new Runnable() {
                    @Override public void run() { remove(g, false); }
                });
                q.button(getString(R.string.saves_delete), new Runnable() {
                    @Override public void run() { remove(g, true); }
                });
                q.button(getString(R.string.cancel), null);
                view.show(q);
            }
        });
        view.show(p);
    }

    private void remove(GameStore.Game g, boolean saves) {
        GameStore.delete(g, saves);
        ((GamesView) view).reload();
    }
}

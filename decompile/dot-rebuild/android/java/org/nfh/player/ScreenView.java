package org.nfh.player;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.LinearGradient;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Shader;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.inputmethod.InputMethodManager;
import android.widget.FrameLayout;

import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

/** Base of all screens: menu items, button hints, popups, touch and gamepad. */
abstract class ScreenView extends View {
    static final class Item {
        String label;
        float x, y, size, maxWidth;
        final RectF hit = new RectF();
        Runnable action;
        float drawSize, selectedSize; // filled by place()
        boolean instant; // no flight
        boolean stays; // acts at once, only its picture flies
    }

    protected final LauncherActivity host;
    protected final MenuText text, body;
    protected final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG | Paint.FILTER_BITMAP_FLAG);
    protected final RectF safe = new RectF(); // the area clear of display cutouts
    protected final List<Item> items = new ArrayList<>();
    protected int selected;
    protected float unit; // one percent of the safe height

    private final Rect insets = new Rect();
    private final RectF rect = new RectF();
    private final Item hintSelect = new Item(), hintBack = new Item();
    private int pressed = -1;
    private int pressedPopup = -1;
    private Popup popup;
    private final List<Item> popupItems = new ArrayList<>();
    private final RectF panel = new RectF();
    private List<String> popupLines;
    private float popupText;
    private String popupTitle;

    ScreenView(LauncherActivity host) {
        super(host);
        this.host = host;
        text = new MenuText(host.getAssets(), false);
        body = new MenuText(host.getAssets(), true);
        setFocusable(true);
        hintSelect.label = caps(R.string.hint_select);
        hintBack.label = caps(R.string.hint_back);
    }

    protected final String caps(int id, Object... args) {
        return getResources().getString(id, args).toUpperCase(Locale.getDefault());
    }

    static String upper(String s) {
        return s.toUpperCase(Locale.getDefault());
    }

    /** Rebuilds the items from the current state. */
    protected abstract void build();

    protected abstract void drawScreen(Canvas c);

    protected boolean showBack() { return true; }

    final void rebuild() {
        if (getWidth() == 0) return;
        safe.set(insets.left, insets.top, getWidth() - insets.right, getHeight() - insets.bottom);
        unit = safe.height() / 100f;
        items.clear();
        build();
        if (selected >= items.size()) selected = Math.max(0, items.size() - 1);
        placeHints();
        layoutPopup();
        invalidate();
    }

    final void setInsets(int left, int top, int right, int bottom) {
        insets.set(left, top, right, bottom);
        rebuild();
    }

    @Override protected void onSizeChanged(int w, int h, int oldW, int oldH) {
        rebuild();
    }

    protected final Item add(String label, float x, float y, float size, float maxWidth, Runnable action) {
        Item item = new Item();
        item.label = label;
        item.x = x;
        item.y = y;
        item.size = size;
        item.maxWidth = maxWidth;
        item.action = action;
        place(item);
        items.add(item);
        return item;
    }

    private void place(Item item) {
        item.drawSize = text.fit(item.label, item.size, item.maxWidth);
        item.selectedSize = text.fit(item.label, item.size * 1.18f, item.maxWidth * 1.08f);
        float half = Math.max(text.width(item.label, item.selectedSize) / 2, item.size * 1.5f) + item.size * 0.3f;
        item.hit.set(item.x - half, item.y - item.size * 0.75f, item.x + half, item.y + item.size * 0.75f);
    }

    private void placeHints() {
        float size = 4.2f * unit, x = safe.left + 3 * unit, y = safe.bottom - 5 * unit;
        float half = Math.max(size * 1.2f, 24 * getResources().getDisplayMetrics().density); // 48 dp high
        float w = size * 2 + text.width(hintSelect.label, size);
        hintSelect.hit.set(x, y - half, x + w, y + half);
        hintSelect.x = x;
        hintSelect.y = y;
        hintSelect.size = size;
        x += w + 4 * unit;
        hintBack.hit.set(x, y - half, x + size * 2 + text.width(hintBack.label, size), y + half);
        hintBack.x = x;
        hintBack.y = y;
        hintBack.size = size;
    }

    protected final void drawItem(Canvas c, Item item, boolean isSelected) {
        if (isSelected) {
            text.draw(c, item.label, item.x, item.y, item.selectedSize, MenuText.YELLOW, MenuText.BLACK,
                    0.2f, true, Paint.Align.CENTER);
        } else {
            // The comic face is thin: it needs the dark edge to stand out from the sky.
            text.draw(c, item.label, item.x, item.y, item.drawSize, MenuText.BLUE,
                    text.comic ? MenuText.BLACK : MenuText.PALE, text.comic ? 0.16f : 0.12f, text.comic,
                    Paint.Align.CENTER);
        }
    }

    protected final void drawTitle(Canvas c, String title, float x, float y, float size) {
        text.draw(c, title, x, y, size, MenuText.WHITE, MenuText.BLACK, 0.22f, false, Paint.Align.CENTER);
    }

    /** Fills the view with a picture, keeping proportions, cropping the bottom (or the sides). */
    protected final boolean drawCover(Canvas c, String name) {
        Bitmap b = host.art.get(name);
        float w = getWidth(), h = getHeight();
        if (b == null) {
            if (gradient == null || gradientHeight != h) {
                gradient = new LinearGradient(0, 0, 0, h, 0xFF2F6FD6, 0xFFEAF4FF, Shader.TileMode.CLAMP);
                gradientHeight = h;
            }
            paint.setShader(gradient);
            c.drawRect(0, 0, w, h, paint);
            paint.setShader(null);
            return false;
        }
        float s = Math.max(w / b.getWidth(), h / b.getHeight());
        rect.set((w - b.getWidth() * s) / 2, 0, (w + b.getWidth() * s) / 2, b.getHeight() * s);
        c.drawBitmap(b, null, rect, paint);
        return true;
    }

    private Shader gradient;
    private float gradientHeight;

    protected final void fill(Canvas c, float l, float t, float r, float b, float radius, int color) {
        paint.setColor(color);
        rect.set(l, t, r, b);
        c.drawRoundRect(rect, radius, radius, paint);
        paint.setColor(0xFF000000);
    }

    protected final void drawBitmap(Canvas c, Bitmap b, float l, float t, float r, float bottom) {
        rect.set(l, t, r, bottom);
        c.drawBitmap(b, null, rect, paint);
    }

    @Override protected final void onDraw(Canvas c) {
        drawScreen(c);
        if (popup != null) drawPopup(c);
        drawHint(c, hintSelect, "xboxa", "A", 0xFF4CAF22);
        if (showBack() || popup != null) drawHint(c, hintBack, "xboxb", "B", 0xFFD33A2C);
    }

    private void drawHint(Canvas c, Item hint, String art, String letter, int color) {
        float r = hint.size * 0.8f, cx = hint.x + r, cy = hint.y;
        Bitmap b = host.art.get(art);
        if (b != null) {
            drawBitmap(c, b, cx - r, cy - r, cx + r, cy + r);
        } else {
            fill(c, cx - r, cy - r, cx + r, cy + r, r, color);
            text.draw(c, letter, cx, cy, hint.size, MenuText.WHITE, 0, 0, false, Paint.Align.CENTER);
        }
        text.draw(c, hint.label, cx + r + hint.size * 0.22f, cy, hint.size, MenuText.WHITE, MenuText.BLACK,
                0.22f, false, Paint.Align.LEFT);
    }

    // Popups

    final Popup popup() { return popup; }

    final void show(Popup p) {
        cancelFlight();
        removeInput();
        popup = p;
        pressed = pressedPopup = -1;
        popupSelected = 0;
        if (p.input != null) ((ViewGroup) getParent()).addView(p.input);
        layoutPopup();
        invalidate();
    }

    final void closePopup() {
        removeInput();
        popup = null;
        invalidate();
    }

    private void removeInput() {
        if (popup == null || popup.input == null) return;
        InputMethodManager keyboard = host.getSystemService(InputMethodManager.class);
        keyboard.hideSoftInputFromWindow(popup.input.getWindowToken(), 0);
        ((ViewGroup) getParent()).removeView(popup.input);
        host.immersive();
    }

    private int popupSelected;

    private void layoutPopup() {
        if (popup == null || getWidth() == 0) return;
        float ph = 80 * unit, pw = ph * 598 / 334;
        if (pw > safe.width() * 0.96f) {
            pw = safe.width() * 0.96f;
            ph = pw * 334 / 598;
        }
        float left = safe.centerX() - pw / 2;
        // Typing popups sit at the top so that the keyboard does not cover them.
        float top = popup.input != null ? safe.top + unit : safe.centerY() - ph / 2;
        panel.set(left, top, left + pw, top + ph);
        float inner = pw * 0.82f;
        popupTitle = upper(popup.title);
        popupText = ph * 0.075f;
        popupLines = body.wrap(upper(popup.message), popupText, inner);
        while ((popupLines.size() - 1) * popupText * 1.2f > ph * 0.29f && popupText > ph * 0.035f) {
            popupText *= 0.9f;
            popupLines = body.wrap(upper(popup.message), popupText, inner);
        }
        popupItems.clear();
        int n = popup.labels.size();
        for (int i = 0; i < n; i++) {
            Item item = new Item();
            item.label = upper(popup.labels.get(i));
            item.x = panel.left + pw * 0.5f + inner * ((i + 0.5f) / n - 0.5f);
            item.y = panel.top + ph * (popup.input != null ? 0.72f : 0.77f);
            item.size = ph * 0.09f;
            item.maxWidth = inner / n;
            item.action = popup.actions.get(i);
            place(item);
            popupItems.add(item);
        }
        if (popup.input != null) {
            FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams((int) inner, FrameLayout.LayoutParams.WRAP_CONTENT);
            lp.leftMargin = (int) (panel.centerX() - inner / 2);
            lp.topMargin = (int) (panel.top + ph * 0.34f);
            popup.input.setLayoutParams(lp);
        }
    }

    private void drawPopup(Canvas c) {
        c.drawColor(0x99000000);
        int color = popup.style == Popup.ERROR ? 0xFFFF5540 : popup.style == Popup.INPUT ? 0xFF7CDC3C : MenuText.YELLOW;
        Bitmap b = host.art.get(popup.style == Popup.ERROR ? "panel_error"
                : popup.style == Popup.INPUT ? "panel_input" : "panel_info");
        float ph = panel.height();
        if (b != null) {
            drawBitmap(c, b, panel.left, panel.top, panel.right, panel.bottom);
        } else {
            fill(c, panel.left, panel.top, panel.right, panel.bottom, ph * 0.05f, color);
            fill(c, panel.left + ph * 0.09f, panel.top + ph * 0.09f, panel.right - ph * 0.09f,
                    panel.bottom - ph * 0.09f, ph * 0.03f, 0xFF1C333D);
        }
        float size = text.fit(popupTitle, ph * 0.11f, panel.width() * 0.82f);
        text.draw(c, popupTitle, panel.centerX(), panel.top + ph * 0.21f, size, color, MenuText.BLACK,
                0.2f, false, Paint.Align.CENTER);
        float y = panel.top + ph * 0.36f;
        for (int i = 0; i < popupLines.size(); i++, y += popupText * 1.2f) {
            body.draw(c, popupLines.get(i), panel.centerX(), y, popupText, MenuText.GREY, MenuText.BLACK,
                    0.14f, false, Paint.Align.CENTER);
        }
        for (int i = 0; i < popupItems.size(); i++) drawItem(c, popupItems.get(i), i == popupSelected);
    }

    // Input

    private static int hit(List<Item> list, float x, float y) {
        for (int i = 0; i < list.size(); i++) if (list.get(i).hit.contains(x, y)) return i;
        return -1;
    }

    /** Touches that hit no item, for scrolling and the neighbor. */
    protected boolean touchOther(MotionEvent e) { return false; }

    @Override public boolean onTouchEvent(MotionEvent e) {
        float x = e.getX(), y = e.getY();
        int action = e.getActionMasked();
        if (locked()) { // only the back button works while a label is in the air
            if (action == MotionEvent.ACTION_UP && showBack() && hintBack.hit.contains(x, y)) host.onBackPressed();
            pressed = -1;
            return true;
        }
        if (action == MotionEvent.ACTION_DOWN) {
            pressed = pressedPopup = -1;
            if (popup != null) {
                pressedPopup = hit(popupItems, x, y);
                if (pressedPopup >= 0) popupSelected = pressedPopup;
            } else {
                pressed = hit(items, x, y);
                if (pressed >= 0 && pressed != selected) {
                    selected = pressed;
                    selectionMoved();
                }
            }
            if (pressed >= 0 || pressedPopup >= 0) {
                host.sounds.play(Sounds.HOVER);
                invalidate();
                return true;
            }
            if (popup == null) touchOther(e);
            return true;
        }
        if (action == MotionEvent.ACTION_UP) {
            if (pressedPopup >= 0 && popup != null && pressedPopup < popupItems.size()
                    && popupItems.get(pressedPopup).hit.contains(x, y)) {
                choose(popupItems.get(pressedPopup));
            } else if (popup == null && pressed >= 0 && pressed < items.size()
                    && items.get(pressed).hit.contains(x, y)) {
                activate(items.get(pressed));
            } else if (hintSelect.hit.contains(x, y)) {
                select();
            } else if (hintBack.hit.contains(x, y) && (showBack() || popup != null)) {
                host.onBackPressed();
            } else if (popup == null && pressed < 0) {
                touchOther(e);
            }
            pressed = pressedPopup = -1;
            return true;
        }
        if (popup == null && pressed < 0) touchOther(e);
        return true;
    }

    protected void activate(Item item) {
        host.sounds.play(Sounds.SELECT);
        if (item.action != null) item.action.run();
    }

    /** True while input has to wait. */
    protected boolean locked() { return false; }

    /** Drops an action that has not run yet. True when there was one. */
    boolean cancelFlight() { return false; }

    protected void selectionMoved() {}

    protected final boolean isPressed(Item item) {
        return pressed >= 0 && pressed < items.size() && items.get(pressed) == item;
    }

    private void choose(Item item) {
        closePopup();
        host.sounds.play(Sounds.SELECT);
        if (item.action != null) item.action.run();
    }

    /** The A button. */
    protected void select() {
        if (popup != null) {
            if (popupSelected < popupItems.size()) choose(popupItems.get(popupSelected));
        } else if (selected < items.size()) {
            activate(items.get(selected));
        }
    }

    /** Closes a popup for the back button. */
    final boolean back() {
        if (popup == null) return false;
        Runnable r = popup.onBack;
        closePopup();
        if (r != null) r.run();
        return true;
    }

    protected void move(int delta) {
        if (items.isEmpty()) return;
        selected = (selected + delta + items.size()) % items.size();
        host.sounds.play(Sounds.HOVER);
        selectionMoved();
        invalidate();
    }

    /** Left and right; screens with two columns override it. */
    protected void moveSide(int delta) {
        move(delta);
    }

    final boolean key(int code) {
        if (locked() && code != KeyEvent.KEYCODE_BUTTON_B)
            return code == KeyEvent.KEYCODE_BUTTON_A || code == KeyEvent.KEYCODE_ENTER
                    || (code >= KeyEvent.KEYCODE_DPAD_UP && code <= KeyEvent.KEYCODE_DPAD_CENTER);
        switch (code) {
            case KeyEvent.KEYCODE_DPAD_UP:
            case KeyEvent.KEYCODE_DPAD_DOWN: {
                int d = code == KeyEvent.KEYCODE_DPAD_UP ? -1 : 1;
                if (popup != null) movePopup(d);
                else move(d);
                return true;
            }
            case KeyEvent.KEYCODE_DPAD_LEFT:
            case KeyEvent.KEYCODE_DPAD_RIGHT: {
                int d = code == KeyEvent.KEYCODE_DPAD_LEFT ? -1 : 1;
                if (popup != null) movePopup(d);
                else moveSide(d);
                return true;
            }
            case KeyEvent.KEYCODE_BUTTON_A:
            case KeyEvent.KEYCODE_DPAD_CENTER:
            case KeyEvent.KEYCODE_ENTER:
                select();
                return true;
            case KeyEvent.KEYCODE_BUTTON_B:
                host.onBackPressed();
                return true;
            default:
                return false;
        }
    }

    private void movePopup(int delta) {
        int n = popupItems.size();
        if (n == 0) return;
        popupSelected = (popupSelected + delta + n) % n;
        invalidate();
    }
}

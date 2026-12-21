# Build 84 world HUD captions

The stock status row is the `dialogs/menu.xml` text field `text`, 520×24,
using `ingame_info`. It is not a log of the player's input. Empty space
can leave it blank; a failed action does not write an English debug message
into it. The diagnostic host still reports dispatch failure when explicitly
opened with F2.

* E:406fb0 builds the world pointer context. E:407240 derives the verb and
  target, then calls UInGameGUI +0x1c at 407749. E:4077a0 is the separately
  dispatched click action. The pointer path distinguishes object standard
  action, floor walk, room destination, selected-item floor, and no verb.
* G:100a3908+0x1c leads to 1000f550, which retains target and verb and sets
  a dirty bit. 1000f141 updates the caption via +0x48 → 1000fc90. This
  obtains inventory context and uses +0x40 → 1000fbb0 → 1000e740 to join
  localized components. The final field write is 1000ff26 → 10013c90.
* G:10062520/10062b60/10062e00/10064300 establish the keys name/string/with/use.
  The verb is localized from the string category. Object and inventory
  names prefer the action category when present and fall back to name; a
  held target uses the with category. The formatter adds the localized
  connector and an ellipsis while awaiting a target. A null result maps
  to a literal empty string (1000feb6–c0).
* Implementation uses the screen's current projection for labels and the
  same pick registry used for release/cursor. Tooltips use the mounted
  level strings with generic fallback; e.g., Peep's inventory key `egg`
  is displayed as “cable,” not renamed from its code identifier.
  Transient yellow notification messages and exact glyph rasterization
  are separate from this caption path.

Verify via `verify_world_caption_b84.py GAME_EXE GFX_DLL GAMEDATA_BND`
in the native evidence folder and the authored `engine_ui` cases.

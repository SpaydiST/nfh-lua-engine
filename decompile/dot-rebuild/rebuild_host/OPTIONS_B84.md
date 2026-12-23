# Build 84: Options

The screen uses the existing 800×600 presentation and the mounted
`dialogs/options.xml`, `mainmenu/strings.xml`, `fonts.xml` and GFX
assets. It does not import, replace or write the original game's
`gameoptions.xml` or saved games. OK accepts the supported draft;
Cancel/Esc discards it. If the user passes a separate rebuilt profile
directory on the command line, OK saves the seven accepted values to
`gameoptions.rebuild.xml` in that directory. The host loads it before
opening the first screen. Without an explicit rebuilt profile the values
remain process-local. A malformed or non-regular settings file is not
overwritten; defaults remain available for the session.

| Control | Position in Build 84 | Host state |
|---|---:|---|
| Overall Volume and mute | 295/252, 251/248 | Supported with the audio gain backend. Initial 96%, unmuted. |
| Music Volume and mute | 295/290, 251/292 | Supported with the audio gain backend. Initial 64%, unmuted. |
| Reset saved games | 262/335 | Authored disabled sprite; no reset command. |
| High Sound Quality | 296/367 | Stock checked state and speaker art; sound mount is not changed. |
| Time Limit | 296/388 | Initial checked. Applies to a new start/restart, not an already running timer. |
| Trick Camera | 296/409 | Initially unchecked, as in the original. When on, the camera follows the neighbour's reaction (native autoscroll flag +4). Saved with the other values. |
| Coloured Mouse Pointers | 296/430 | Checked initially. Live preview of both [cursor banks](CURSOR_B84.md) if all 12 pairs installed from gfxdata and the pinned adjacent game.exe. Otherwise checked, noninteractive. |
| Cancel / OK | 262/455, 402/455 | Revert / accept. |

A noninteractive row can show the authored hover description; it never
dispatches a settings change. The optional contrast outline and a font
fallback are host accommodations. The original settings file is not overridden
and preview audio does not alter the user's system volume.

## Native paths

* Game.exe constructor 0x40a8c0 uses 96 and 64 (0x40a8d6 and
  0x40a8dd), then clears the master/music mute flags (+0x10/+0x11),
  sets quality +0x14 to 1, coloured cursors +0x2d to 1, autoscroll +4
  to 0 and time limit +5 to 1. Its XML parser/writer, 0x409ef0 and
  0x40a920, are separate from these defaults. Values from a user's
  original settings file need not match this fresh Options seed.
* The original settings writer is reached through `0x4029f0 →
  0x40f0a0 → 0x40a920`. It writes the timer, cursor choice, separate
  audio mutes and volume values along with other settings. The rebuilt
  file is intentionally not that format or location; committing from
  its Options dialog is the trigger for writing the supported subset.
* 0x4018bb retains GameOptions; 0x4018ef..0x401916 packages the shown
  values. GFXEngine 0x1001a963 loads options.xml. 0x1001aa50 swaps
  ordinary menu and options panels using GUI +0x34/+0x38; 0x1001aa80
  reverses the swap.
* Speaker frames are empty in XML. GFX 0x10021057..0x1002105d passes
  the quality number to 0x10021a90. Argument 1 attaches
  `gui/main/box_links.tga` and `gui/main/box_rechts.tga` at 0/281 and
  543/281. Argument 0 clears these images. A screenshot without
  speakers is not evidence that the XML should omit the frames.
* Both meters are ProgressBar objects (vtable 0x100a3fac), not the
  thumb Slider class. At 0x1000b9bb..0x1000b9db the horizontal
  pointer position becomes `clamp((x-left)*100/104, 0, 100)`.
  0x1000be29..0x1000be5f splits the bar at
  `floor(104*value/100)`: front/hover clips to its filled left
  portion while back clips to the right remainder. The authored
  `steps=15` reaches +0x58 (0x1000bd66) but this mouse/fill path does
  not quantize to 15 levels. Both separate pictures matter around
  translucent pixels; layering all of back under front is not exact.
* 0x10020043 and 0x100200e1 clear the paired mute when changing the
  corresponding bar. At 0x100219ae..0x100219df each value and mute
  is sent as a separate field. EXE 0x402692..0x4026f2 selects 0
  through a mute or forwards the separate volume into SFX calls
  0x40f030 and 0x40f070. These divide by 100. Muting music is not
  the same as pausing the track.

`verify_options_b84.py PE_DIRECTORY DATA_DIRECTORY` tests the pinned
PEs and mounted XML/art without loading or running native code. The
portable `engine_ui` case asserts live hit regions, accurate decoded
art pixels, font box and hover text, paired mute, endpoints and
draft/commit/cancel. It also checks the separate settings-file round trip,
atomic replacement, malformed-file preservation, and that no original
settings or scores are changed. On Windows, `verify_windows_gui.py` runs the
built host: `options` toggles and saves Trick Camera and relaunches, `sound`
measures mute, volume and Cancel on the default output device.

## Sound quality: source data and output format are different

Run `python3 -BO rebuild_host/verify_quality_b84.py GAME_AND_GFX_DIR PATH_TO_SFXENGINE_DLL [DATA_DIR]`.
Only input files are read. The verifier pins all three image hashes. Optional
WAV-header counts describe the supplied archives, not in-game playback.

* GFXEngine 0x1001fb8c flips the draft +0x20, updates the speaker images
  and checkbox, then publishes a quality event. Cancel at 0x10020583 copies
  saved +0x1c back to +0x20 and republishes that value at 0x10020688.
  Event dispatch slot +0x2c reaches game.exe 0x402790.
* Game.exe 0x402818 / 0x402839 calls file-system slot +0x34 with 1 or 0.
  Its 0x402ec0 implementation only sets +0x414; 0x403961 selects +8 or +4
  based on that flag. At 0x40316a, initialization uses `sfxdata.bnd`,
  then 0x40323f aliases +8 to +4. The adjacent `sfxdatahigh.bnd` string
  is not proof that a toggle remounts this archive in this supplied image.
* At 0x402853 the game queries the SFX engine (+8), and invokes +0xc only
  if the value changed. SFXEngine.dll vtable 0x10014300 sends this to
  0x100074e0: quality 0 selects 22050 Hz and 1 selects 44100 Hz. The
  Miles backend slot +0x4c at 0x100035b0 reaches 0x100020b0; the call
  at 0x1000215b requests the chosen rate, 16 bits, two channels, flags 0.
* Supplied BND census: all 276 WAVs in the standard pack are mono PCM16
  at 22050 Hz. The high pack has 275 at 44100 Hz and one at 22050 Hz.
  These are source rates, not the driver's output configuration.

The host checkbox remains noninteractive. Enabling it requires a live
output-rate switch including currently playing music, effect and jingle
lifetime, rollback after Cancel, and no loss of explicitly supplied packs.
A checkbox-only change or picking a different BND is not this behavior.

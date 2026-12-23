# Build 84 fonts: resource binding and raster evidence

The source is `gamedata.bnd:fonts.xml` (UTF‑16). The five `install`
rows are **files**, not face names: `acmesa.ttf`, `acmesai.ttf`,
`acmesab.ttf`, `bluehigh.ttf`, `bluehigc.ttf`. The 48 `font` rows
reference font **families** and specify nominal sizes, bold/slanted styles.
This fixture asks for A.C.M.E. Secret Agent, Blue Highway, Blue Highway
Condensed and Courier New; its `locale` sets charset 0.

## What this change supports

Extract the original game data and point the reconstructed host at its
`data` folder. If you have these five files, put them beside `gamedata.bnd`,
not in `gfxdata.bnd` or beside the reconstructed EXE. The host now loads
the declared loose files for this process only and passes the authored
charset for resource-backed labels. It does not install system fonts, copy
assets, contact fonts sites or modify data. Unknown names, missing files
and unusable resources do not block startup. Windows can still use an
already installed matching font; otherwise it substitutes a system face.

None of the five loose files were in the local split media or bin84
attachments. Both BND archives were checked for font files. Their absence
does not establish the contents of all possible releases; do not claim a
stock-face render from the confirmed media alone. If replacing versions,
the current [Blambot ACME Secret Agent](https://blambot.com/products/acme-secret-agent)
and [Typodermic Blue Highway](https://typodermicfonts.com/public-domain/)
are different releases, not verified copies of these exact Build 84
resources. No font files are included in this change.

## Native inspection (GFXEngine.dll preferred virtual addresses)

* `0x10024015/0x1002403c` reads and applies the locale; `0x10024085/
  0x1002409f` gets the install file and calls slot +0x1c, `0x10023b50`.
  It prefixes UTF‑16 `..\data\` at `0x100a1f88`, converts the path at
  `0x10031160`, and invokes AddFontResourceA at `0x10023be4`.
  `0x10023cd2` invokes RemoveFontResourceA. The reconstructed host's selected
  data directory replaces the CWD-dependent prefix and uses private Win32
  registration to avoid machine-wide changes.
* `0x10034310` prepares LOGFONT: height = −2 × XML size (0x1003434e),
  400/700 weight, the italic flag and the authored charset.
  `0x100343b9` enumerates the authored family. `0x10034425/0x10034443`
  create a font via CreateFontIndirectW/A respectively.
* `0x100341f5` calls GetTextExtentPoint32W. `0x10034673–0x1003469f`
  adds a negative last-character C bearing to the ink extent before halving
  both dimensions (does not inject an unrelated padding width).
* `0x1003491c–0x1003496e` builds a top-down monochrome DIB at 2× logical
  dimensions. `0x10034a2e → 0x1003ccf9` draws through TextOutW.
  `0x10034830–0x100348a4` counts covered pixels in each 2×2 block and
  maps 0…4 to 0/63/127/191/255 at `0x1009f4a0`.

The last three observations describe the original raster, **not** a
claim that the reconstruction's Win32 label painter uses this 1-bit
supersampling or matches glyphs pixel-for-pixel. Line breaks, stacking and
alignment do follow the native block (`text_layout.hpp`).

On Windows 11 the pages were drawn with the authored faces and, in
`verify_windows_gui.py --cases fonts`, with families that do not exist. GDI
then substitutes a system face and the painter shrinks it until it fits. The
faces were also installed for the test user, so this run does not single out
private registration as their source.

## Gameplay HUD fields

The right HUD updates the text of existing authored fields rather than
creating new system-font labels. GFXEngine `0x10006a3f` stores the text;
`0x10006c52–0x10006cc6` binds the nested font role and
`0x10006add/0x10006b39/0x10006b6b` handle alignment. Updates use named
`menuright` fields (`0x10014bc1/0x10014e4a/0x10014eb0/0x10015a3c`).
The host now resolves the same layout roles for time, rating, percent
and trick count both during the intro and in gameplay, including
bottom-right alignment for rating/percent. Rendering the result overlay
retains these style choices. Counter semantics are unchanged.
The portable test checks font, nominal size, weight, alignment and
retention under the overlay using the supplied game data. It does not
prove the installed Windows face or exact glyph rasterization.

## Checks

From the engine directory:

```sh
python3 -BO rebuild_host/verify_fonts_b84.py GFXEngine.dll DATA_DIR
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  rebuild_host/test_game_fonts.cpp rebuild_assetmap/asset_map.cpp \
  rebuild_bnd/bnd.cpp -lz -o /tmp/nfh-build84-font-test
/tmp/nfh-build84-font-test DATA_DIR/gamedata.bnd "$(mktemp -d)"
```

The pinned PE verifier checks registration and raster instructions without
executing the original DLL. The C++ test checks original manifest decoding
and safe file resolution without passing synthetic bytes to a font API.
Strict Win32 x86 Host compilation checks integration.

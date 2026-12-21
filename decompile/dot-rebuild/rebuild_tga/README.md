# Build 84 texture data: bounded TGA decoder

Standalone C++17 decoder. Provide the TGA member bytes after extracting the
resource archive. The result is a tight, contiguous RGBA8 buffer, origin at the
top left, plus width and height. This does not open files, execute the original
game, or assume a DirectDraw or GFXEngine object layout.

## Supported inputs

- Uncompressed true color (type 2) and true-color RLE (type 10); no color map.
- 24-bit BGR → opaque RGBA8. Ordinary 32-bit BGRA retains the fourth byte,
  whether its descriptor advertises 0 or 8 attribute bits (the native reader
  preserves that byte in both cases). No alpha premultiplication/unpremultiplication.
- Build 84 extension: depth 24 + attribute count 8 means three stored bytes
  RGB565/alpha, not ordinary BGR. Supports type 2 and 10; pass
  `DecodeOptions{limit,false}` to disable this layout. Channel expansion is the native
  zero-filled convention (maximum channels are R=248, G=252, B=248).
- Build 84 depth 16 + attribute count 4: little-endian ARGB4444. The four
  nibbles expand into the high halves of the output channels, **including
  alpha**: e.g. bytes `34 12` → RGBA `20 30 40 10` in hex, not `22 33 44 11`.
  Depth 16 + attribute count 0 is accepted as opaque RGB565 **only** with
  the matching developer tag. Both support type 2 and 10. Set
  `allow_build84_16bit=false` to disable both.
- All four descriptor origins normalize to top-left; screen placement X/Y is
  irrelevant to returned texture coordinates. Image ID bytes are skipped.
- Run and raw packets can straddle rows for game compatibility. Both must fit
  the declared image and stored payload. Trailing bytes are ignored after all
  pixels; when the 2.0 footer signature is present, its offsets bound pixel
  bytes so a truncated image cannot borrow footer/metadata bytes. For 16-bit
  images the developer directory and its payload spans are bounded; a present
  tag 0x1000 must be unique and contain matching A/R/G/B masks. Other tags
  and extension-area fields (including Attributes Type) are not interpreted.

No guessed palette/gray, 15-bit or other 16-bit layouts, interleaved, gamma, or extension-area color
processing. These cases are separate in the original code and outside this
module. Errors return empty output; dimensions, size arithmetic, input and
packet bounds are checked before allocating decoded pixels. Default bound:
16,777,216 pixels (~64 MiB RGBA); callers can choose a smaller policy.

## Spec versus observed game behavior

[TGA File Format Specification 2.0](https://www.ludorg.net/amnesia/TGA_File_Format_Spec.html),
Image Specification §5.6 and Run-length Encoding of Images, is the source for
the 18-byte header layout, origin bits, type numbers, packet count and optional
2.0 footer. The spec directs encoders not to put more than one row in a run
packet. This decoder accepts them because the original expands the packet
across a row flush. Horizontal origin normalization implements the spec; the
examined native path tests vertical origin only. The output alpha of ordinary
24-bit files is always 255: format #3 is semantically opaque even if native
uncompressed stores 0xff and native RLE stores 0 in the unused byte.

Static verification used the supplied Build 84 PE32 reference game.exe SHA-256
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`
and GFXEngine.dll SHA-256
`d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f`.
Baseline export: `decompile/recreation_b84/src/base/Base_zlib_inflate.cpp`,
0x41f5d0 at lines 1967–2330 and 0x41f100 at lines 1728–1965 (the writer,
not the reader); format masks at `Base_errors_strings.cpp` 0x416760–0x4168d0.

| Evidence in the reference PE | Confirmed behavior |
|---|---|
| game.exe 0x416dd9 → 0x41f5d0; GFXEngine.dll 0x10033ee9 → 0x1003c3e0 | Corresponding reader entry points. Both read 0x12 bytes and test descriptor 0x20 in the prologue. |
| 0x41f62e–0x41f63a, 0x41f8bf–0x41f8e1 | Compressed selector uses type threshold 9. Bottom-origin starts at the last output row and negates pitch. This reconstruction only accepts standard true-color types 2 and 10, not every number the native selector would route. |
| 0x41f6e1–0x41f721; 0x41ee80 → 0x41eb30 | Depth 16, four attribute bits selects format 9. With zero bits the reader inspects developer tag 0x1000 for four 32-bit masks; we require a positive RGB565 match rather than falling back to format 8. |
| 0x416760, 0x4167e0, 0x416860, 0x4168d0 | Format 9 masks (A,R,G,B) are F000, 0F00, 00F0, 000F; format 6 masks are 0000, F800, 07E0, 001F. Both are present in release textures. |
| 0x418f60 → 0x4187a0 and 0x418690 | Conversion #9 → #1 zero-fills all low nibbles (maximum 240). #6 → #3 zero-fills RGB low bits and has no alpha, normalized here to opaque. |
| 0x41f726–0x41f738, 0x41f73d | For depth 24, descriptor count 8 selects internal format 5; other counts select format 3. Depth 32 selects format 1. This decoder limits ordinary 24-bit files to attribute count 0. |
| 0x41f9bb–0x41fa0d and 0x41faa1–0x41fafb; 0x41fa41–0x41fa96 and 0x41fb1c–0x41fb69 | Raw and run readers consume 3 or 4 bytes; each row flush occurs mid-packet without discarding the remainder. |
| 0x41fc0a → 0x4189e0; 0x41f9f1, 0x41fadf | Uncompressed 24-bit expands to a raw DWORD with high byte 0xff; RLE reads the raw 24-bit word with zero high byte. For #3 these both display as opaque. Format #5's alpha is byte 2. |
| writer 0x41f100 relays format 5 to 0x418b30 → 0x418920; conversion 0x418b40–0x418b92 | The 24+8 writer serializes low RGB565 bytes plus A8, and native format-5 expansion shifts channel bits without replication. |

These observations establish storage/decoding semantics, not interchangeability
with the native exception handling or surface ABI. The game/DLL were inspected
as bytes only. The unit tests contain no game assets.

Release check: the supplied `gfxdata.bnd` (SHA-256
`c70da0381aa72777278ea23fc57f6573c11cdcb7f0d8d027dfe3c2439fbebe24`)
decoded all 4,453 TGA members: 4,257 ARGB4444, 76 tagged RGB565, 116 BGRA32,
4 BGR24. An independent check compared all 94,034,049 16-bit pixels against
their stored masks. The 84×115 normalized RGBA frame `woody/W_triumph_0022.tga`
has CRC32 `e861c171`. These numbers describe this archive only, not a runtime
allowlist or proof of scene or animation fidelity.

## Build and test

    g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic tga.cpp test_tga.cpp -o tga_test
    ./tga_test

Tests use exact golden RGBA fixtures, all 65,536 possible words for each
16-bit layout, a 128-pixel packet, every origin, 16/24/32-bit raw/RLE,
developer mask checks, metadata both before and after the directory, footer
boundaries, truncation, invalid fields, decode caps, and 512 seeded scenes
compared across uncompressed/RLE and an independent pixel oracle.

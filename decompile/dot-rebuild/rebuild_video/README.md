# Portable Build 84 raster subset

This is ordinary C++17 with no Windows headers, game files, external libraries,
or absolute addresses in callable code. It reconstructs a small portion of the
software pixel-processing pipeline. It is not a replacement DirectDraw context,
does not implement the sprite renderer as a whole, and does not recreate a game or an AVI/BMP container.

## Source evidence

Paths below are relative to decompile/recreation_b84/src/ in the original
decompiler export. Addresses are Build 84 game.exe VAs, not GFXEngine.dll RVAs.

| Portable function | Evidence |
|---|---|
| pixel_layout | base/Base_errors_strings.cpp 0x4166d0 and 0x416740 give stored bytes per pixel; 0x416760, 0x4167e0, 0x416860 and 0x4168d0 return masks. Enum names come from base/Base_xml_parser_log.cpp 0x422b40. Y and indexed formats intentionally have no RGB mask. |
| software_layout | base/Base_errors_strings.cpp 0x416a10: pitch = align8((width + 3) * bytes), allocation = pitch * height + 3 * bytes, first pixel begins after that 3-pixel prefix. Overflow is rejected instead of emulating an unsafe 32-bit wrap; the base allocation is not made here. |
| copy_rows | video/Video_DirectDraw1Context.cpp 0x427230 and 0x4282e0: copy the width in stored bytes then advance the independent pitches. No presentation, DirectDraw locking, viewport, or flipping is modeled. |
| split_a8r5g6b5 | video/Video_ddraw_crash.cpp 0x419490: allocate destination format 6 and 17, place the source DWORD's low word in 6 and byte 2 in 17. Distinct slots for row width, row count and pitch. The model requires format 5 as documented; no speculation about source validation in the game. |
| convert_565 | base/Base_xml_writer.cpp 0x418350 (3→6) and 0x418690 (6→3), selected by 0x418f60. Expansion shifts bits into the high channel bits without replication, so RGB565 white becomes R=248 G=252 B=248, not (255,255,255). |
| a4r4g4b4_to_a8 | base/Base_xml_writer.cpp 0x418850 reads the high byte and masks it with 0xf0. Alpha 15 becomes 240, not 255. |
| xrgb_to_bgr24 | base/Base_xml_writer.cpp 0x418920 packs three stored bytes per pixel in both block and remainder paths. The caller supplies pitch; no assumption about the game AVI writer's row alignment. |

Data uses explicit little-endian byte order, even on a big-endian build host.
The view API accepts independent signed pitches (including bottom-up memory),
does not overwrite row padding, and rejects undersized, overflowing, or
overlapping byte footprints before a copy. Negative pitch, documented no-op
for empty dimensions, and returning false on invalid arguments are portable
API choices, not binary ABI claims. No generic color conversion or alpha
blend is guessed.

## Build and test

    g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic video_pixels.cpp test_video_pixels.cpp -o video_pixels_test
    ./video_pixels_test

The test covers all 17 formats, all 65,536 RGB565 values in each original
2-pixel loop position and an odd-width row, inverse mask/round-trip tests,
both pitch directions, 24-bit packing, split planes, padding preservation and
rejected inputs. The game and Windows display stack are not run by this test.

## Two software painters verified against the supplied PE32

Reference game.exe SHA-256:
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
Static inspection only; the EXE and DLL were not executed or changed.
The pointer-chain checks below can be reproduced with GNU objdump on the same
reference build; none of those addresses are used by the compiled source.

| Function | Direct binary evidence |
|---|---|
| paint_opaque_xrgb | Image factory 0x425c40 selects destination 3 / opaque source 3, 6 or 8 via jump tables 0x4264d0 and 0x4264f4. The 80386 branch calls 0x424b50 at 0x425d87, which installs vtable 0x4dedb0. Slot 7 at 0x4dedcc is 0x42d3d0. |
| x1r5g5b5_to_xrgb | Vtable slot 9 is 0x42d5c0 and requests format 3 through 0x418f60 for non-3 input. The source-8 route stores 0x418740 at 0x4190c0. 0x418760–0x418783 masks 0x7c00, 0x03e0 and 0x1f, ignores input bit 15, and shifts each five-bit channel left three within an otherwise zero output byte. The format-6 normalization is already covered by convert_565. |
| paint_solid_32 | Color factory 0x426560 chooses 1/3 and CPU mode 0 → 0x425840 at 0x426608. Vtable 0x4df148 has slot 6 0x4328d0 and slot 7 0x432350. 0x4328d0 packs descriptor bytes at +4,+5,+6 into 0xffRRGGBB; 0x4323d8–0x4323ec stores the packed DWORD across each row and adds the destination pitch. |

In the opaque image painter, object +4 gives the draw origin through
0x423d20 (returns context +0x18), object +8 is the normalized source.
0x42d443–0x42d469 form and intersect the sprite rectangle with the clip.
0x419a00 uses signed max of left/top and signed min of right/bottom, and
returns a zero rectangle when either dimension is empty. 0x42d48f–0x42d4d7
compute source and destination starts from that intersection; then the
0x42d4f1–0x42d533 loops copy groups of four DWORDs plus any remainder.
Raw source high bytes are copied, not blended. Source 6/8 expansion moves
them to zero before the draw, whereas an already format-3 sprite is not
reconverted. The local raster model additionally guards the supplied
surface bounds and invalid views before writing; these guards are not
claimed to be the original binary's ABI or error handling.

The tests exhaust all 65,536 packed format-8 values, and compare 10,944
sprite placement / viewport / row-orientation cases to an independent
pixel oracle. They also verify solid color packing, sentinels, empty
intersections, and rejection without writes. No blend or other factory
behavior is inferred from proximity to these methods.

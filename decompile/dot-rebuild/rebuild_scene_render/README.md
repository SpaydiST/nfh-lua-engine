# Build 84 resolved sprite compositor

The input is a palette of borrows of already-resolved top-left RGBA sprites
(e.g. `rebuild_tga` decoded textures) and a vector of draw commands. A draw says
which sprite, its target-pixel origin, which of the five native draw buckets,
and optionally an additional clip. The output is a caller-owned format-3
little-endian B,G,R,X framebuffer with its existing background intact.
Only pixels inside the sprite, the global viewport, the per-draw clip (if any),
and the target surface can change. Comparison and tests can inspect its X
byte; it is **not** framebuffer alpha.

The compositor deliberately does not resolve asset names, animation, visibility,
camera coordinates, backgrounds, transforms, native tree passes or overlays.
It does not replay placement messages. In particular, if a later phase
reorders a bucket, the caller must submit that bucket in its resulting list
order. Out-of-range buckets are errors; no higher layer alias, Y-sort, object
ID sort or cross-bucket sort key is invented.

Use the [portable playback adapter](MEDIA_PLAYBACK.md) for registry
snapshots, exact activation journals, frame cadence, optional BND media,
and typed PCM candidates over these raster primitives.

## Alpha must be explicit

- **Opaque:** use the normalized format-3 copy primitive; input A is ignored
  and X is set to 255 by this adapter.
- **Straight:** prepare B,G,R,A with `(channel*A+127)/255`, then use the
  native 80386 alpha-word primitive from `rebuild_video`.
- **Premultiplied:** swap R/B without rescaling and apply the same native
  primitive; visible color values greater than alpha are rejected. This
  prevents invalid packed-channel inputs without silently modifying them.
- There is no implicit alpha detection or normalization based on scanning
  arbitrary pixels. The two alpha modes can differ even when the input RGB
  values happen to be no higher than its alpha.

Straight normalization is a portable input convention, not a claim that the
original prepared all texture data this way. The repository's
`source/mod/window-alpha/WindowAlphaFix.cpp` uses that same rounded expression
in its optional straight-alpha path, but its blend arithmetic differs from the
original 80386 arithmetic. The compositor intentionally uses the latter.

The caller supplies actual storage as a borrowed span. Dimensions, signed
pitch, storage length, order indices, optional aliases and budgets are checked
before drawing. The adapter only normalizes visible pixels, reusing one
scratch tile no larger than the largest visible sprite, with total visible
work capped separately. Very large clipping arithmetic uses a wider type
rather than reproducing x86 overflow. Damage or a later raster failure is not
a recoverable GPU/API mode; this implementation never calls the original.

## Native evidence (static PE32 disassembly)

Reference GFXEngine.dll SHA-256
`d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f`;
game.exe SHA-256
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
The original executables were not launched or modified.

| Recovered relation | Evidence |
|---|---|
| Five ordered scene draw buckets | GFXEngine.dll VA 0x10024ad0 calls 0x10025060. 0x1002507a takes EDI+0x10 as the first sentinel pointer field; 0x1002507d initializes the remaining bucket count to 5; 0x100250c7 advances by 0x0c; 0x100250cf loops. Thus the original walks ascending native bucket index. |
| Traverse the existing node order | 0x1002508f starts from sentinel->next, 0x100250ae loads node+0x08, 0x100250b8 calls 0x1002a790, 0x100250bd follows next, and 0x100250bf checks the sentinel. 0x10025653–0x10025682 takes sentinel->prev, creates a node, replaces the sentinel tail and sets the previous node's next: the ordinary placement path appends. This does not recover all mutations of that order. |
| A bucket pass is not the whole scene | After 0x100250cf, separate tree traversal starts at 0x100250d1 and 0x10025143, and another pass can run through 0x100251db. No ordering relative to those phases is supplied by this module. |
| Clipped origin and alpha | game.exe 0x42d3d0/0x42dcf0 use the half-open intersection routine at 0x419a00. The alpha setup 0x42df40 requests format 1 through 0x418f60; 0x418f9b–0x418fbf returns the same-format surface without recomputing its channels. At 0x42de2d–0x42de71, alpha weights the three destination channels by `(256-A)/256` using truncation, then adds the normalized source word. Color of the backdrop uses B,G,R only. |

## Build and tests

From this directory:

    g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic scene_render.cpp ../rebuild_video/video_pixels.cpp test_scene_render.cpp -o scene_render_test
    ./scene_render_test

Exact fixtures cover interleaved buckets, same-bucket ties, source/global/item
clipping, padding preservation and negative pitch, all 256 alpha levels, and
invalid commands that must not write. The seeded suite compares 256 frames to
an independent per-pixel compositor. These are portable framebuffer tests,
not a scene captured from a running game.

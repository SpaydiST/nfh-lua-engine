"""Pin the GFXEngine code behind TEXT_BLOCK_B84.md: text blocks, message box and record panel.

python3 verify_text_block_b84.py GFXEngine.dll
Reads the PE as data only. Nothing is loaded or executed.
"""
from pathlib import Path
import sys

from verify_menu_b84 import Image


def verify(gfx):
    g = Image(gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    # Dialog defaults: white text.
    g.ops({
        0x100068ab: "b8ff000000",            # mov eax, 0xff
        0x100068b0: "89442434",              # mov dword ptr [esp + 0x34], eax
        0x100068b4: "89442430",              # mov dword ptr [esp + 0x30], eax
        0x100068b8: "8944242c",              # mov dword ptr [esp + 0x2c], eax
    })
    # Alignment and colour setters, soft-wrap flag.
    g.ops({
        0x1002d3e0: "894834",                # mov dword ptr [eax + 0x34], ecx
        0x1002d3e3: "895030",                # mov dword ptr [eax + 0x30], edx
        0x1002d3f9: "8d4647",                # lea eax, [esi + 0x47]
        0x1002d402: "885002",                # mov byte ptr [eax + 2], dl
        0x1000c950: "8b481c",                # mov ecx, dword ptr [eax + 0x1c]
        0x1000c953: "885138",                # mov byte ptr [ecx + 0x38], dl
    })
    # Block layout: wrap only with +38, split at LF, tallest line height shared, empty lines half of it.
    g.ops({
        0x1002d13c: "385f38",                # cmp byte ptr [edi + 0x38], bl
        0x1002d1e9: "66837d000a",            # cmp word ptr [ebp], 0xa
        0x1002d232: "8bf5",                  # mov esi, ebp
        0x1002d236: "d1fe",                  # sar esi, 1
        0x1002d266: "8b442410",              # mov eax, dword ptr [esp + 0x10]
        0x1002d26a: "3bc8",                  # cmp ecx, eax
        0x1002d2aa: "ff5008",                # call dword ptr [eax + 8]
        0x1002d2ad: "85c0",                  # test eax, eax
        0x1002d2b6: "2bc2",                  # sub eax, edx
        0x1002d2b8: "d1f8",                  # sar eax, 1
        0x1002d2c4: "895740",                # mov dword ptr [edi + 0x40], edx
    })
    # Vertical alignment +30: 1 bottom, 2 centre.
    g.ops({
        0x1002d2d0: "8b4730",                # mov eax, dword ptr [edi + 0x30]
        0x1002d2d3: "48",                    # dec eax
        0x1002d2e1: "7418",                  # je 0x1002d2fb
        0x1002d2e3: "48",                    # dec eax
        0x1002d2f0: "2bc3",                  # sub eax, ebx
        0x1002d2f7: "d1fb",                  # sar ebx, 1
        0x1002d2fb: "8b5f10",                # mov ebx, dword ptr [edi + 0x10]
        0x1002d2fe: "2b5f40",                # sub ebx, dword ptr [edi + 0x40]
        0x1002d301: "03d9",                  # add ebx, ecx
        0x1002d34a: "2bc2",                  # sub eax, edx
        0x1002d34c: "d1f8",                  # sar eax, 1
    })
    # Horizontal alignment +34: 1 right, 2 centre.
    g.ops({
        0x1002cff2: "8b4634",                # mov eax, dword ptr [esi + 0x34]
        0x1002cff5: "48",                    # dec eax
        0x1002cff6: "741c",                  # je 0x1002d014
        0x1002cff8: "48",                    # dec eax
        0x1002d005: "2bc3",                  # sub eax, ebx
        0x1002d00a: "d1f8",                  # sar eax, 1
        0x1002d00c: "03c1",                  # add eax, ecx
        0x1002d01e: "2bca",                  # sub ecx, edx
        0x1002d020: "03c8",                  # add ecx, eax
    })
    # Soft break: LF always, blank with a two-blank margin.
    g.ops({
        0x10038413: "663d0a00",              # cmp ax, 0xa
        0x1003842a: "8d145a",                # lea edx, [edx + ebx*2]
        0x1003842d: "3b542468",              # cmp edx, dword ptr [esp + 0x68]
        0x10038436: "f68018590b1020",        # test byte ptr [eax + 0x100b5918], 0x20
    })
    # Message box: ceil((text + offset.y) / band), slack halved.
    g.ops({
        0x1000d669: "b201",                  # mov dl, 1
        0x1000d713: "8b4804",                # mov ecx, dword ptr [eax + 4]
        0x1000d716: "034c2424",              # add ecx, dword ptr [esp + 0x24]
        0x1000d71a: "8d4419ff",              # lea eax, [ecx + ebx - 1]
        0x1000d71f: "f7fb",                  # idiv ebx
        0x1000d728: "7d03",                  # jge 0x1000d72d
        0x1000d749: "0fafc3",                # imul eax, ebx
        0x1000d750: "2bc2",                  # sub eax, edx
        0x1000d752: "2bc1",                  # sub eax, ecx
        0x1000d755: "2bc2",                  # sub eax, edx
        0x1000d757: "d1f8",                  # sar eax, 1
        0x1000d759: "894518",                # mov dword ptr [ebp + 0x18], eax
        0x1000d81a: "0faf44240c",            # imul eax, dword ptr [esp + 0xc]
        0x1000d823: "03c8",                  # add ecx, eax
    })
    # Record: red dots by score, pale ones up to reachable, 35/529 and step 9.
    g.ops({
        0x1001c2b3: "8b7114",                # mov esi, dword ptr [ecx + 0x14]
        0x1001c333: "8b7110",                # mov esi, dword ptr [ecx + 0x10]
        0x1001c3b3: "8b7118",                # mov esi, dword ptr [ecx + 0x18]
        0x1001c433: "8b7120",                # mov esi, dword ptr [ecx + 0x20]
        0x1001ca6d: "c745bc23000000",        # mov dword ptr [ebp - 0x44], 0x23
        0x1001ca74: "c745c011020000",        # mov dword ptr [ebp - 0x40], 0x211
        0x1001cb1a: "83c009",                # add eax, 9
        0x1001cb69: "8b0db0c00c10",          # mov ecx, dword ptr [0x100cc0b0]
        0x1001cb94: "8b0dacc00c10",          # mov ecx, dword ptr [0x100cc0ac]
    })
    # Who calls what.
    g.calls(0x10038360, 0x1002d164)
    g.calls(0x1002cf50, 0x1002d32f)
    g.calls(0x1000c950, 0x1000d671)
    g.calls(0x1000c7f0, 0x1000d6a0)
    g.calls(0x1000d790, 0x1000d75c)
    g.calls(0x1000d5e0, 0x1001663f)
    g.calls(0x1001d510, 0x1001f436)
    g.calls(0x1001c270, 0x1001cb43, 0x1001cc7b)
    g.calls(0x1001c2f0, 0x1001caaf, 0x1001cd08)
    g.calls(0x1001c370, 0x1001cf0e)
    g.calls(0x1001c3f0, 0x1001cf87)
    print("B84_TEXT_BLOCK_OK", g.count, "PE checks")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: verify_text_block_b84.py GFXEngine.dll")
    verify(Path(sys.argv[1]))

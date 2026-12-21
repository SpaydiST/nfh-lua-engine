#!/usr/bin/env python3
"""Read only: compare Peep Woody startup evidence with the supplied Build 84 PE32."""
import argparse
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile

SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
LOADER_SHA256 = "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f"
ASSET_SHA256 = "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42"
TABLE = {
    0x4E5250: 0x471A40, 0x4E5268: 0x471A40, 0x4E5564: 0x479040, 0x4E0CD8: 0x436B20,
    0x4E52A4: 0x472E90, 0x4E08F4: 0x441110, 0x4E1774: 0x441110,
}
TEXT = {
    0x4E0C80: "anc", 0x4E0AF8: "tutorial_3", 0x4E8EFC: "normal",
    0x4E8214: "start", 0x4E8A74: "decline", 0x4E5580: "idle1", 0x4E5574: "idle2",
}
CHECKS = [
    ("placement parser and Woody destination", 0x439FE0, 0x43AB40, {
        0x43A1B7: "push 0x4e0c80", 0x43A207: "call 0x4718b0",
    }),
    ("raw XML actor placement", 0x43EA50, 0x43EBF0, {
        0x43EAE7: "call 0x444670", 0x43EB0D: "call 0x439fe0",
    }),
    ("Woodys scripted intro and literal normal", 0x471390, 0x471B10, {
        0x4714FE: "call 0x477f60", 0x47153E: "call 0x444d30",
        0x471589: "mov ecx,dword ptr ds:0x51a96c",
        0x4715A5: "call dword ptr [edx+0x20]",
        0x47170D: "mov ecx,dword ptr [ecx+0x10]", 0x471725: "call 0x4764b0",
        0x471755: "call 0x444d30", 0x47175A: "push 0x5", 0x47175E: "call 0x438550",
        0x471765: "push 0x4e0af8", 0x471784: "call 0x413840",
        0x4717BC: "mov dword ptr [eax],0x4e7990",
        0x4719B9: "call 0x4716f0", 0x4719E3: "call 0x4714a0",
        0x471A0D: "call 0x471570", 0x471AD1: "call 0x471960",
    }),
    ("missing route schedules decline", 0x475C80, 0x476220, {
        0x475DBB: "mov ecx,dword ptr ds:0x51af2c",
        0x475DEF: "call 0x477f60", 0x475E26: "call 0x444d30",
    }),
    ("Walk child resolves literal and immediately dispatches Move", 0x4762E0, 0x476420, {
        0x476330: "call 0x448d70", 0x47634E: "mov ecx,dword ptr [esi+0xc]",
        0x476363: "call 0x475850", 0x47637E: "call 0x444d30",
    }),
    ("replay AddAction XML time stored as parsed number", 0x44DF00, 0x44E240, {
        0x44E1E9: "call 0x4139f0", 0x44E1EE: "mov dword ptr [esi+0x28],eax",
    }),
    ("action time passed through message handler", 0x441110, 0x441340, {
        0x44126B: "mov edx,dword ptr [esi+0x28]", 0x4412C0: "call 0x447630",
    }),
    ("idle threshold and random selection", 0x479040, 0x479170, {
        0x479064: "mov eax,dword ptr [ebp+0x54]", 0x479075: "mov dword ptr [ecx+0xc],eax",
        0x47907B: "add edx,0x168", 0x479083: "jae 0x479153", 0x47908C: "push 0x2",
        0x479090: "call 0x435810", 0x479095: "mov esi,dword ptr [eax*4+0x51b430]",
        0x4790E8: "call 0x477f60", 0x479124: "call 0x444d30",
    }),
    ("idle action pointer order", 0x4B66B0, 0x4B66DB, {
        0x4B66B0: "push 0x4e5580", 0x4B66B5: "push 0x51b430",
        0x4B66BF: "push 0x4e5574", 0x4B66C4: "push 0x51b434",
    }),
    ("named-object input, priority, door branch, wrapper", 0x43F5B0, 0x43FA61, {
        0x43F659: "call 0x4454a0", 0x43F694: "call 0x4484d0",
        0x43F6F1: "push 0x10", 0x43F6F8: "call 0x43c2b0",
        0x43F749: "push 0x2", 0x43F74B: "call 0x43c2b0",
        0x43F782: "call 0x44bce0", 0x43F95F: "call 0x472dc0",
        0x43F967: "push 0x1", 0x43F98B: "call 0x447730",
    }),
    ("interrupt handler requeues non-immediately", 0x447730, 0x447A00, {
        0x447932: "push 0x0", 0x447957: "call 0x444d30",
    }),
    ("named request wrapper launches child and restores context", 0x472E90, 0x473025, {
        0x472F0E: "call 0x444d30", 0x473007: "call 0x472cb0",
    }),
    ("queue helper versus actor update pop/peek", 0x444D30, 0x444F80, {
        0x444D62: "call 0x478f90", 0x444D6D: "je 0x444d98",
        0x444D89: "call dword ptr [edx+0x8]", 0x444D93: "call 0x478f50",
        0x444E1D: "call dword ptr [edx+0x8]", 0x444E22: "je 0x444e80",
        0x444E27: "call 0x478f50", 0x444E34: "call 0x478eb0",
    }),
    ("door approach immediately queues Move and continuation", 0x44A7B0, 0x44AAF0, {
        0x44A859: "call 0x445aa0", 0x44A966: "mov byte ptr [edi+0x14],0x1",
        0x44A970: "push 0x1", 0x44A989: "call 0x444d30", 0x44A9E6: "push 0x1",
        0x44AA22: "call 0x4757a0", 0x44AA3B: "call 0x444d30",
    }),
    ("WalkStep arrival requires both coordinates", 0x47CB50, 0x47D024, {
        0x47CF93: "call 0x437550", 0x47CFA0: "cmp ecx,dword ptr [ebp+0xc]",
        0x47CFA9: "cmp edx,dword ptr [ebp+0x10]",
        0x47CFFD: "call dword ptr [edx+0xc]", 0x47D00D: "mov al,0x1",
    }),
    ("normal zero launch offset in RoomTransition constructor", 0x474050, 0x474125, {
        0x47406F: "xor ebx,ebx", 0x474109: "mov dword ptr [esi+0x20],ebx",
    }),
    ("paired transition departure, launch, busy and commit", 0x4741E0, 0x474A60, {
        0x474317: "call 0x437970", 0x4743D1: "call 0x437550",
        0x47446D: "mov eax,dword ptr [esi+0x20]", 0x47447B: "call 0x473f60",
        0x474480: "push 0x1", 0x474496: "call 0x444d30",
        0x474721: "push 0x8", 0x474723: "call 0x43c2b0",
        0x4749A2: "call 0x437970", 0x4749D7: "call 0x43c280", 0x4749E4: "call 0x43c280",
    }),
    ("indirect route uses both visibility bits", 0x4471A0, 0x447570, {
        0x4472AB: "push 0x20", 0x4472B2: "call 0x43c2b0",
        0x4472C3: "push 0x20", 0x4472C5: "call 0x43c2b0",
    }),
    ("separate GUI pointer path", 0x407DC0, 0x408180, {
        0x40806F: "call 0x406fb0", 0x408077: "call 0x407240",
        0x4080A7: "call 0x4077a0",
    }),
    ("authored Loader boundary and AddObject visible field", 0x409110, 0x409530, {
        0x40942F: "mov ecx,dword ptr [edi+0x2c]",
        0x409437: "call dword ptr [eax+0x8]", 0x4094AC: "call dword ptr [eax+0x10]",
    }),
    ("AddObject forwards emitted visibility rather than reading raw XML", 0x43EA50, 0x43EB39, {
        0x43EAEE: "mov al,byte ptr [esi+0x14]", 0x43EB0D: "call 0x439fe0",
    }),
]

# Loader PE base is 0x10000000; the source evidence is image-relative.
LOADER_TABLE = {
    0x100276CC: 0x10004330,  # GameLoader virtual +8 from game 0x409437
    0x1002756C: 0x100097D0,  # AddActionMsg virtual +8
}
LOADER_TEXT = {
    0x1002757C: "inv", 0x10027584: "auto", 0x10027590: "action",
    0x100279F0: "time", 0x10027F38: "loop", 0x1002816C: "frame",
}
LOADER_CHECKS = [
    ("live LoadLevel resolves generic/episode graphics before actions", 0x10004330, 0x10004970, {
        0x100043E5: "push 0x10027814", 0x100043FC: "push 0x10027804",
        0x1000465F: "mov ebp,0x10027798", 0x100048D9: "push 0x10027784",
        0x100048E9: "call 0x10004f70", 0x10004901: "call 0x10004f70",
    }),
    ("animation begin and frame increments", 0x100019AD, 0x10001BD3, {
        0x10001A20: "mov ecx,dword ptr ds:0x1003e960",
        0x10001A95: "mov byte ptr [edi+0x34],cl", 0x10001A98: "mov dword ptr [edi+0x38],0x0",
        0x10001AAA: "mov ecx,dword ptr ds:0x1003e704",
        0x10001BB1: "inc dword ptr [edi+0x38]",
    }),
    ("animation end stores length and loop flag", 0x10001F10, 0x10002080, {
        0x1000201C: "mov edx,dword ptr [edi+0x38]", 0x10002021: "mov cl,byte ptr [edi+0x34]",
        0x10002042: "call 0x10005270",
    }),
    ("animation metadata writes and exact duration lookup", 0x10005270, 0x100054B0, {
        0x100052F1: "mov dword ptr [eax],ecx", 0x100052F3: "mov dword ptr [eax+0x4],edx",
        0x10005482: "mov al,byte ptr [esi+0x14]",
        0x10005489: "mov eax,dword ptr [esi+0x10]", 0x1000548E: "or eax,0xffffffff",
    }),
    ("action time literal, actor/object length and emitted field", 0x1000A6A1, 0x1000AB71, {
        0x1000A6A1: "push 0x10027590", 0x1000A6C3: "call 0x1000b4c0",
        0x1000A84B: "mov ecx,dword ptr ds:0x1003e144",
        0x1000A865: "push 0x10027584", 0x1000A886: "je 0x1000aa0a",
        0x1000A8C1: "push 0x1002757c", 0x1000A8B1: "call 0x10005540",
        0x1000A8FD: "call 0x10005340",
        0x1000A949: "push 0x1002757c", 0x1000A982: "call 0x10005340",
        0x1000A995: "jl 0x1000a99b", 0x1000A9EA: "dec eax",
        0x1000A9FD: "jg 0x1000aa03", 0x1000AA05: "mov dword ptr [ebp+0x28],eax",
        0x1000AA1B: "call 0x1000c680", 0x1000AA23: "mov dword ptr [ebp+0x28],eax",
        0x1000AA28: "mov dword ptr [ebp+0x28],0x0", 0x1000AB6E: "call dword ptr [edx+0x8]",
    }),
    ("AddAction message constructor", 0x1000B4C0, 0x1000B504, {
        0x1000B4E8: "mov dword ptr [eax],0x10027564",
    }),
    ("Loader message dispatches to game's matching virtual slot", 0x100097D0, 0x10009814, {
        0x100097FD: "call dword ptr [eax+0x13c]",
    }),
    ("time literal registration", 0x1001E470, 0x1001E48C, {
        0x1001E470: "push 0x100279f0", 0x1001E475: "push 0x1003e144",
    }),
]


def map_rva(data, va):
    pe, = struct.unpack_from("<I", data, 0x3C)
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("not a PE file")
    machine, count = struct.unpack_from("<HH", data, pe + 4)
    optional_size, = struct.unpack_from("<H", data, pe + 20)
    optional = pe + 24
    magic, = struct.unpack_from("<H", data, optional)
    base, = struct.unpack_from("<I", data, optional + 28)
    if (machine, magic) != (0x14C, 0x10B):
        raise ValueError("not an i386 PE32 file")
    rva = va - base
    for i in range(count):
        section = optional + optional_size + i * 40
        virtual, raw_size, raw_position = struct.unpack_from("<III", data, section + 12)
        if virtual <= rva <= virtual + raw_size - 4:
            return raw_position + rva - virtual
    raise ValueError(f"{va:#x} unmapped")


def disassemble(exe, start, stop, objdump):
    result = subprocess.run(
        [objdump, "-d", "-Mintel", "--no-show-raw-insn", "-j", ".text",
         f"--start-address={start:#x}", f"--stop-address={stop:#x}", str(exe.resolve())],
        check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    if "file format pei-i386" not in result.stdout:
        raise ValueError("unexpected objdump format")
    output = {}
    for line in result.stdout.splitlines():
        match = re.fullmatch(r"\s*([0-9a-fA-F]+):\s+([^\n]+)", line)
        if match:
            addr, instruction = match.groups()
            output[int(addr, 16)] = " ".join(instruction.lower().split())
    return output

def require(condition, message):
    if not condition:
        raise ValueError(message)


def verify_assets(path):
    if hashlib.sha256(path.read_bytes()).hexdigest() != ASSET_SHA256:
        raise ValueError("not the verified modified BND")
    with zipfile.ZipFile(path) as archive:
        def read_xml(name, fragment=False):
            contents = archive.read(name)
            encoding = "utf-16" if contents.startswith((b"\xff\xfe", b"\xfe\xff")) else "cp1252"
            value = contents.decode(encoding)
            if fragment:
                value = "<root>" + re.sub(r"^\s*<\?xml[^?]*\?>", "", value) + "</root>"
            return ET.fromstring(value)

        layout = read_xml("level_peep/level.xml")
        require(layout.get("name") == "level13", "incorrect Peep native identifier")
        rooms = {room.get("name"): room for room in layout.findall("room")}
        require("anc" not in rooms and "ancy" in rooms, "anc/ancy mismatch missing")
        woody = [(room.get("name"), actor.get("position"), actor.get("layer"))
                 for room in rooms.values() for actor in room.findall("actor") if actor.get("name") == "woody"]
        require(woody == [("room3", "364/375", "4")], f"unexpected Woody placements {woody!r}")
        path_names = ("room3", "room2", "room1", "room4", "ancy")
        for a, b in zip(path_names, path_names[1:]):
            require(any(n.get("name") == b for n in rooms[a].findall("neighbor")),
                    f"missing directed edge {a} -> {b}")
        placements = {door.get("name") for room in rooms.values() for door in room.findall("door")}
        peep_objects = read_xml("level_peep/objects.xml", True)
        definitions = {door.get("name") for door in peep_objects.findall("door")}
        missing = {"kit/anc", "anc/kit"}
        require(missing.issubset(definitions) and not missing.intersection(placements),
                "door availability observation changed")

        def coordinate_pair(raw):
            return tuple(map(int, raw.split("/")))

        for room, other, own, paired, hotspot, focal, action, obj_anim, next_actor, ticks in (
            ("room3", "room2", "room3/room2", "room2/room3", "woody", (282, 413),
             "enter", "woody_enter", None, "18"),
            ("room2", "room3", "room2/room3", "room3/room2", "woody_out", (518, 420),
             "leave", "woody_leave", "ms3", "23"),
        ):
            link = rooms[room].find(f"./neighbor[@name='{other}']")
            require(link is not None and link.get("doorin") == own and link.get("doorout") == paired,
                    f"directed door pair changed: {own}")
            placed = rooms[room].find(f"./door[@name='{own}']")
            require(placed is not None and "visible" not in placed.attrib,
                    f"authored visibility omission changed: {own}")
            definition = peep_objects.find(f"./door[@name='{own}']")
            require(definition is not None, f"missing definition: {own}")
            point = definition.find(f"./hotspot[@name='{hotspot}']")
            require(point is not None, f"missing hotspot: {own}/{hotspot}")
            position = coordinate_pair(placed.get("position"))
            offset = coordinate_pair(point.get("offset"))
            require(tuple(a + b for a, b in zip(position, offset)) == focal,
                    f"first-door position changed: {own}/{hotspot}")
            spec = definition.find(f"./action[@name='{action}'][@actor='woody']")
            require(spec is not None and spec.get("actoranim") == "inv" and
                    spec.get("objanim") == obj_anim and spec.get("objnextanim") == "ms" and
                    spec.get("actornextanim") == next_actor and spec.get("time") == ticks and
                    spec.get("noise", "0") == "0", f"first-door action changed: {own}/{action}")

        root = read_xml("generic/objects.xml", True)
        woody_actor = root.find("./actor[@name='woody']")
        require(woody_actor is not None, "missing generic Woody")
        require(read_xml("level_peep/objects.xml", True).find("./actor[@name='woody']") is None,
                "unexpected episode-specific Woody actor")
        specs = {"decline": "ms2", "start": None, "idle1": "ms2", "idle2": "ms2"}
        for action, next_ in specs.items():
            entry = woody_actor.find(f"./action[@name='{action}']")
            require(entry is not None and entry.get("actor") == "woody" and
                    entry.get("actoranim") == action and entry.get("time") == "auto" and
                    entry.get("actornextanim") == next_ and not entry.get("objanim") and
                    entry.get("noise", "0") == "0", f"unexpected action: {action}")
        require(read_xml("level_peep/anims.xml").find("./object[@name='woody']") is None,
                "unexpected episode-specific Woody animation")
        animations = read_xml("generic/anims.xml").find("./object[@name='woody']")
        gfx = read_xml("generic/gfxdata.xml", True).find("./object[@name='woody']")
        require(animations is not None and gfx is not None, "missing generic Woody gfx/animation")
        frames = {f.get("image"): f.get("offset") for f in gfx.iter("file")}
        for name, kind, count, first, offset in (
            ("decline", "oneshot", 19, "w_nono_0000.tga", "421/334"),
            ("ms2", "loop", 8, "w_ms2_0004.tga", "416/335"),
            ("start", "oneshot", 9, "w_triumph_0022.tga", "420/336"),
            ("idle1", "oneshot", 31, "w_clock_0000.tga", "422/334"),
            ("idle2", "oneshot", 22, "w_toc_0000.tga", "423/334"),
        ):
            animation = animations.find(f"./animation[@name='{name}']")
            require(animation is not None and animation.get("type") == kind,
                    f"missing {kind} animation {name}")
            assets = animation.findall("frame")
            require(len(assets) == count and assets[0].get("gfx") == first and frames.get(first) == offset,
                    f"frame/gfx facts changed for {name}")
    print("BND verified: exact room/placement, first-door pair, startup actions and frame/offsets.")


def verify_image(path, sha, slots, literals, checks, objdump, label):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == sha, f"not the verified {label} image")
    for address, expected in slots.items():
        actual, = struct.unpack_from("<I", data, map_rva(data, address))
        if actual != expected:
            raise ValueError(f"{label} virtual slot {address:#x}: {actual:#x} != {expected:#x}")
    for address, expected in literals.items():
        offset = map_rva(data, address)
        literal = (expected + "\0").encode("utf-16-le")
        require(data[offset:offset + len(literal)] == literal, f"{label}: unexpected UTF-16 literal at {address:#x}")
    instruction_count = 0
    for desc, start, stop, checks_at in checks:
        instructions = disassemble(path, start, stop, objdump)
        for address, expected in checks_at.items():
            actual = instructions.get(address)
            if actual != expected:
                raise ValueError(f"{desc}, {address:#x}: expected {expected!r}, got {actual!r}")
            instruction_count += 1
        print(f"{desc}: {len(checks_at)} instructions verified")
    print(f"Verified {label}: {instruction_count} instructions, {len(slots)} slots, {len(literals)} literals; image not launched.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("gamedata_bnd", type=Path)
    parser.add_argument("--loader", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    verify_image(args.game_exe, SHA256, TABLE, TEXT, CHECKS, args.objdump, "Build 84 EXE")
    if args.loader:
        verify_image(args.loader, LOADER_SHA256, LOADER_TABLE, LOADER_TEXT, LOADER_CHECKS, args.objdump,
                     "Build 84 Loader.dll")
    verify_assets(args.gamedata_bnd)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError, struct.error, ET.ParseError, zipfile.BadZipFile) as error:
        sys.exit(str(error))

"""Static checks only: python verify_native_door_input.py game.exe [gamedata.bnd [Loader.dll]]."""

from collections import Counter
import hashlib
from pathlib import Path
import struct
import sys
import xml.etree.ElementTree as ET
import zipfile


SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"


LOADER_SHA256 = "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f"
CREATE_LIST = b"?createMsgList@@YA?AV?$ref@UMsgList@@U1@@core@@XZ\0"


class PE:
    def __init__(self, path, expected_hash=SHA256):
        self.data = path.read_bytes()
        sha = hashlib.sha256(self.data).hexdigest()
        if sha != expected_hash:
            raise ValueError(f"{path.name}: unknown Build 84 image: {sha}")
        pe, = struct.unpack_from("<I", self.data, 0x3c)
        if self.data[pe:pe+6] != b"PE\0\0L\1" or self.data[pe+24:pe+26] != b"\x0b\x01":
            raise ValueError("not a PE32 i386 image")
        count, = struct.unpack_from("<H", self.data, pe + 6)
        size, = struct.unpack_from("<H", self.data, pe + 20)
        base, = struct.unpack_from("<I", self.data, pe + 52)
        self.sections = []
        self.checked = 0
        for i in range(count):
            va, length, offset = struct.unpack_from("<III", self.data, pe + 24 + size + 40*i + 12)
            self.sections.append((base + va, length, offset))

    def check(self, va, expected):
        wanted = bytes.fromhex(expected) if isinstance(expected, str) else expected
        for start, n, offset in self.sections:
            if 0 <= va - start <= n - len(wanted):
                a = offset + va - start
                actual = self.data[a:a+len(wanted)]
                if actual != wanted:
                    raise ValueError(f"{va:#x}: {actual.hex()} != {wanted.hex()}")
                self.checked += 1
                return
        raise ValueError(f"unmapped VA {va:#x}")

    def edge(self, va, opcode, target):
        prefix = bytes.fromhex(opcode)
        self.check(va, prefix + struct.pack("<i", target - va - len(prefix) - 4))

    def pointer(self, va, target):
        self.check(va, struct.pack("<I", target))


def verify_image(path):
    p = PE(path)

    # Floor/room, ordinary used object, and the two scheduled combine branches.
    for push, gate, blocked, recheck, pending, submit in (
        (0x43faf8, 0x43fb0f, 0x43fb16, 0x43fb39, 0x43fc84, 0x43fc58),
        (0x43f647, 0x43f659, 0x43f660, 0x43f694, 0x43fa47, 0x43f98b),
        (0x440347, 0x440359, 0x440360, 0x44037f, 0x4406d7, 0x4403de),
        (0x440406, 0x440418, 0x44041f, 0x440442, 0x4406d7, 0x4406b3),
    ):
        p.check(push, "6a01")
        p.edge(gate, "e8", 0x4454a0)
        p.edge(blocked, "0f84", pending)
        p.edge(recheck, "e8", 0x4484d0)
        p.edge(submit, "e8", 0x447730)
    for branch, tail in ((0x43fb40, 0x43fc84), (0x43f6af, 0x43fa45),
                         (0x440386, 0x4406d7), (0x440449, 0x4406d7)):
        p.edge(branch, "0f84", tail)
    for va, body in (
        (0x43fa47, "8b17 8b7514 8bcf ff12 8b4e50 3bcb 7405 8b01 ff5004 897e50"),
        (0x43fc84, "8b06 8b7f14 8bce ff10 8b4f50 3bcd 7405 8b11 ff5204 897750"),
        (0x4406d7, "8b5500 8b7f14 8bcd ff12 8b4f50 85c9 7405 8b01 ff5004 896f50"),
        (0x43f5e7, "895e50"), (0x43faa7, "896e50"), (0x43fd37, "895e50"),
        (0x43b0fd, "8b7e50 3bfd 742b"), (0x43b120, "ff5008"),
        (0x43b148, "8b4e0c"),
    ):
        p.check(va, body)

    # World+0x0c receives Loader!createMsgList. Its +0x0c pop repeats
    # until +0x10 returns true. The blocked slot above runs before this;
    # neither dispatch happens after the frame increment or actor update.
    p.pointer(0x53f03c, 0xfb154)
    p.pointer(0x53f048, 0xfb42a)
    p.pointer(0x53f04c, 0xdc1b0)
    p.check(0x4fb42a, b"Loader.dll\0")
    p.pointer(0x4fb154, 0xfb388)
    p.check(0x4fb38a, CREATE_LIST)
    p.check(0x43ba18, "8b2d b0c14d00")
    p.check(0x43ba60, "ffd5 83c404 8bf8")
    p.check(0x43ba83, "8b0f 894e0c")
    p.check(0x43b148, "8b4e0c 8b11 ff5210 84c0")
    p.edge(0x43b152, "0f85", 0x43b1db)
    p.check(0x43b158, "8b4e0c 8b01 8d542414 52 ff500c")
    p.check(0x43b1a3, "ff5208 84c0")
    p.edge(0x43b1d6, "e9", 0x43b148)
    p.check(0x43b2d6, "41 84c0 894e54")
    p.edge(0x43b2f5, "e8", 0x439cd0)

    # Container Open child: the last argument controls byte +4. The
    # initial approach is not protected by an as-yet nonexistent child.
    # No stock predicate between first-content lookup and flag 0x10.
    p.edge(0x43f6e8, "e8", 0x445500)
    p.check(0x43f6ed, "8b4c2410 6a10 c644245008")
    p.edge(0x43f6f8, "e8", 0x43c2b0)
    p.check(0x43f6fd, "85c0 7444 8b5704 51 8bc4 8910 8d442420 8964243c 50")
    p.edge(0x43f712, "e8", 0x4753e0)
    p.check(0x4751fb, "6a00 6a00")
    p.edge(0x475223, "e8", 0x477f60)
    p.edge(0x47524c, "e8", 0x444d30)
    p.check(0x477f82, "8d442438 50 8d4c2438 51")
    p.edge(0x477f98, "e8", 0x477ed0)
    p.check(0x477f08, "8b442420 8a08 8b54241c 33c0 8a02 51 8bce 50")
    p.check(0x477d66, "8a442418")
    p.check(0x477d78, "884604 c7460802000000")
    # Open schedules Transfer with interrupt=0 and close=0, amount=1.
    # Transfer remains ahead through the take/surprise and commit.
    p.check(0x475274, "6a00 6a00 6a01")
    p.edge(0x47529d, "e8", 0x47ea40)
    p.edge(0x4752b8, "e8", 0x444d30)
    p.check(0x47ea61, "8d442430 50 8d4c2430 51")
    p.edge(0x47ea8b, "e8", 0x47e9b0)
    p.edge(0x47ea03, "e8", 0x47e910)
    p.check(0x47e910, "8b442418 8b542414 56 8bf1 33c9 8a08 33c0 8a02 51")
    p.edge(0x47e97a, "e8", 0x47e650)
    p.check(0x47e675, "8a442434 884604 c7460803000000")
    p.pointer(0x4e5c00 + 8, 0x47ee40)
    p.edge(0x47efc9, "e8", 0x47eb20)
    p.check(0x47efce, "84c0 746a")  # empty -> 47f03c, not Take
    for flags, use in ((0x47efe5, 0x47f007), (0x47f03e, 0x47f079)):
        p.check(flags, "8a4604 50 6a00")
        p.edge(use, "e8", 0x477f60)
    p.edge(0x47f139, "e8", 0x47ec60)
    p.check(0x47f1be, "83f804")
    p.check(0x47f1db, "b001")

    # Active-job queue scans on priority 1, plus the paired transition flag.
    p.check(0x4454c0, "8b4808 397108 7c0d 8a5904 84db 7406 8b00 3bc2 75eb")
    p.check(0x4454e1, "397008 7c06 32c0 5e c20800 b001")
    p.check(0x447771, "8b4808 8b7c2444 397908 7c12 80790400 740c")
    p.check(0x447812, "ff520c")
    p.edge(0x447859, "e8", 0x478f50)
    p.edge(0x447957, "e8", 0x444d30)
    p.check(0x47406f, "33db 895c2418 885e04 c7460802000000")
    p.edge(0x474700, "e8", 0x413780)
    p.check(0x47470e, "884604")
    p.edge(0x474723, "e8", 0x43c2b0)
    p.edge(0x4748b6, "e8", 0x4741e0)
    p.check(0x47420e, "c6462501")
    p.edge(0x474212, "e8", 0x43c280)
    p.edge(0x474221, "e8", 0x43c280)
    p.edge(0x474270, "e8", 0x444f80)
    p.edge(0x4742e8, "e8", 0x444fe0)
    p.edge(0x474317, "e8", 0x437970)
    p.check(0x474385, "33ed")
    p.check(0x4743de, "8a4e04 51 55")
    p.edge(0x474418, "e8", 0x478030)
    p.edge(0x477f1a, "e8", 0x477d50)
    p.pointer(0x4e546c + 0x0c, 0x476f50)

    # With no current room, origin and destination use room-only searches
    # from (0,0). Compare the result list lengths, not cost or elapsed time.
    p.check(0x4484ed, "8b461c")
    p.check(0x4485a1, "8b4e24")
    p.check(0x4485d4, "8b4e20")
    p.edge(0x4485c5, "e8", 0x448270)
    p.edge(0x4485f4, "e8", 0x448270)
    p.check(0x4485f9, "8b4c2428 3b4c241c 8d4c242c 0f92c3")
    p.check(0x4482b7, "c6462401")
    p.edge(0x4482fb, "e8", 0x448060)

    # Virtual interrupt -> swapped transition and retained elapsed timing.
    p.pointer(0x4e5370 + 8, 0x474590)
    p.pointer(0x4e5370 + 0x0c, 0x474af0)
    p.edge(0x474b1f, "0f84", 0x474f99)
    p.check(0x474b54, "8b4e0c 894e10")
    p.check(0x474b6e, "897e0c")
    p.check(0x474ba7, "8b4e18 894e14")
    p.check(0x474bc2, "897e18")
    p.edge(0x474c70, "e8", 0x43c280)
    p.edge(0x474c7c, "e8", 0x43c280)
    p.edge(0x474cad, "e8", 0x474a20)
    p.edge(0x474d11, "e8", 0x474130)
    p.edge(0x474d5d, "e8", 0x444fe0)
    p.edge(0x474df8, "e8", 0x445ba0)
    p.edge(0x474e64, "e8", 0x445ba0)
    p.check(0x474e99, "8b761c 33c0 3bf3 741e 2b742434 8d740eff")
    p.check(0x474eb4, "8d442430 7c04 8d442434 8b00")
    p.edge(0x474ec3, "e8", 0x473f60)
    p.check(0x47449b, "8b5b54 2b5e20 85ed 895e1c")
    p.edge(0x4749a2, "e8", 0x437970)
    p.edge(0x4749d7, "e8", 0x43c280)
    p.edge(0x4749e4, "e8", 0x43c280)
    p.check(0x4749ef, "c6460401")
    print(f"{p.checked} static checks; SHA-256 {SHA256}")


def verify_loader(path):
    p = PE(path, LOADER_SHA256)
    # Loader export #2 creates the concrete list used by World.
    p.pointer(0x1002b314, 0x2b392)
    p.check(0x1002b392, CREATE_LIST)
    p.check(0x1002b31a, "0100")
    p.pointer(0x1002b30c, 0x9310)
    p.edge(0x10009336, "e8", 0x10009380)
    p.check(0x100093d1, "c706 c4750210")
    for slot, method in ((8, 0x10009040), (12, 0x100090d0), (16, 0x100091a0)):
        p.pointer(0x100275c4 + slot, method)
    # Append before the sentinel: next=sentinel, prev=sentinel.prev.
    p.check(0x10009076, "8b7e08 8b5704")
    p.check(0x10009083, "51 52 57 56")
    p.edge(0x1000908c, "e8", 0x100094d0)
    p.check(0x10009512, "8b4d10 8b450c 8b5514 8906 894e04 8b0a 85c9 894e08")
    p.check(0x100090a1, "896f04 8b4504 5f 8928")
    # Pop sentinel.next, not sentinel.prev; empty tests list size.
    p.check(0x100090f3, "8b4508 85c0 56 57 7402 8b00 8b7808")
    p.check(0x10009122, "8b30 3bf0 7432 8b4604 8b0e 8908 8b16 8b4604 894204")
    p.check(0x100091a0, "8b510c 33c0 85d2 0f94c0")
    print(f"{p.checked} static Loader FIFO checks; SHA-256 {LOADER_SHA256}")


def verify_asset_timing(data):
    with zipfile.ZipFile(data) as arc:
        for stage, expected in {
            "peep": {(9, 25):4, (15, 24):4, (18, 23):5, (18, 24):1},
            "mail": {(9, 25):4, (15, 24):2, (18, 23):4},
            "sofa": {(9, 25):4, (15, 24):2, (18, 23):4},
        }.items():
            scope = "level_" + stage
            def xml(name):
                return arc.read(f"{scope}/{name}.xml").decode("latin-1").split("?>", 1)[-1]
            objects = ET.fromstring("<definitions>" + xml("objects") + "</definitions>")
            definitions = {d.get("name"):d for d in objects.findall("door")}
            rooms = ET.fromstring(xml("level")).findall("room")
            placed = {room.get("name"):{d.get("name") for d in room.findall("door")
                                       if d.get("visible", "true") == "true"} for room in rooms}
            def ticks(door, action):
                matches = [a.attrib["time"] for a in definitions[door].findall("action")
                           if a.get("actor") == "woody" and a.get("name") == action]
                if len(matches) != 1:
                    raise ValueError(f"{scope} {door}: ambiguous action {action}")
                return int(matches[0])
            actual = Counter()
            for room in rooms:
                for link in room.findall("neighbor"):
                    source, target = link.attrib["doorin"], link.attrib["doorout"]
                    if source in placed[room.attrib["name"]] and target in placed[link.attrib["name"]]:
                        actual[ticks(source, "enter"), ticks(target, "leave")] += 1
            if actual != expected:
                raise ValueError(f"{scope}: observed Woody door timings changed: {actual}")
            print(f"{scope}: {sum(actual.values())} directed placed links, enter/leave ticks {dict(sorted(actual.items()))}")


if __name__ == "__main__":
    if len(sys.argv) not in (2, 3, 4):
        raise SystemExit(__doc__)
    verify_image(Path(sys.argv[1]))
    if len(sys.argv) >= 3:
        verify_asset_timing(Path(sys.argv[2]))
    if len(sys.argv) == 4:
        verify_loader(Path(sys.argv[3]))

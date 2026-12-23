"""Pin the tables behind DISPATCH_B84.md: World random callers, script messages, job slots.

python3 verify_dispatch_b84.py game.exe
Reads the PE as data only. Nothing is loaded or executed.
"""
from pathlib import Path
import re
import struct
import sys

from verify_menu_b84 import Image

SHA = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
TEXT = (0x401000, 0x4DC000)
IGNORED = 0x401000
# Sink slot: (replay log writer, LevelScript handler, message).
MESSAGES = {
    0x74: (0x43E160, 0x441300, "LookAtObjectMsg"), 0x78: (0x43E250, 0x43FA70, "GoToPosMsg"),
    0x7C: (0x43E070, 0x43F5B0, "UseObjectMsg"), 0x94: (0x43DEB0, 0x4417A0, "StartLevelMsg"),
    0xAC: (0x43DE20, 0x440D40, "GameOverAnimMsg"), 0xBC: (0x43DD50, 0x440CB0, "AddIconMsg"),
    0xC4: (0x43DCB0, 0x440C10, "PauseActorMsg"), 0xCC: (0x43DC40, 0x440B10, "StopJobMsg"),
    0xD8: (0x43DB70, 0x440A40, "SetAnimMsg"), 0xEC: (0x43DA10, 0x440930, "SetStdActionMsg"),
    0xF0: (0x43D7A0, 0x4407F0, "AddObjectTriggerMsg"), 0xF4: (0x43D8F0, 0x440890, "AddNoiseTriggerMsg"),
    0x100: (0x43D710, 0x43F500, "ChangeMoveTypeMsg"), 0x108: (0x43DF20, 0x43FD00, "CombineMsg"),
    0x10C: (0x43D6A0, 0x43F4F0, "EndCombinationMsg"), 0x110: (0x43D5E0, 0x43F3D0, "AddIngredientMsg"),
    0x114: (0x43D470, 0x442FE0, "CreateCombinationMsg"), 0x11C: (0x43D330, 0x43F2C0, "EndInvObjMsg"),
    0x120: (0x43D3A0, 0x43F310, "AddInvObjImgMsg"), 0x124: (0x43D290, 0x4436E0, "CreateInvObjMsg"),
    0x128: (0x43D1D0, 0x43F190, "SetFlagMsg"), 0x12C: (0x43D110, 0x43F0C0, "AddContentMsg"),
    0x130: (0x43D0A0, 0x43F020, "ChangeActorMsg"), 0x13C: (0x43CED0, 0x441110, "AddActionMsg"),
    0x140: (0x43CDC0, 0x43EE80, "SetSpeedMsg"), 0x144: (0x43CD50, 0x43EE30, "EndGLObjMsg"),
    0x148: (0x43CC90, 0x43ED70, "AddHotSpotMsg"), 0x14C: (0x43DAB0, 0x4409F0, "SetLevelSizeMsg"),
    0x150: (0x43CB70, 0x43ECA0, "AddNeighborMsg"), 0x154: (0x43CAB0, 0x43EBF0, "SetPosMsg"),
    0x15C: (0x43C6C0, 0x4435C0, "CreateGLObjMsg"), 0x168: (0x43E390, 0x440FD0, "ActivateAnimMsg"),
    0x16C: (0x43CA40, 0x43EBA0, "EndRoomMsg"), 0x170: (0x43C9A0, 0x43EB40, "BeginRoomMsg"),
    0x174: (0x43C890, 0x442E60, "CreateRoomMsg"), 0x180: (0x43C780, 0x43EA50, "AddObjectMsg"),
}
NO_FOLLOWUP, NO_TRIGGER, NEVER = 0x44A6B0, 0x44A6F0, 0x44A700
# Job table: (run +8, interrupt +c). Triggers +10/+14 are the defaults in every one.
JOBS = {
    0x4E19D0: (None, NO_FOLLOWUP, "ApproachJob"), 0x4E1A30: (None, NO_FOLLOWUP, "GoToThenJob"),
    0x4E1A00: (None, 0x44AE20, "CombineJob"),
    0x4E5278: (0x472E90, 0x473030, "interaction owner"), 0x4E52B4: (None, 0x473200, "look"),
    0x4E52E4: (None, NO_FOLLOWUP, "EnterJob"), 0x4E52FC: (None, NO_FOLLOWUP, "LeaveJob"),
    0x4E534C: (None, 0x474AF0, "RoomTransitionJob"), 0x4E5388: (0x475160, 0x475050, "OpenObjectJob"),
    0x4E53B8: (None, NO_FOLLOWUP, "MoveJob"), 0x4E53E8: (None, 0x4762A0, "WalkToRoomJob"),
    0x4E5418: (0x476530, NO_FOLLOWUP, "SequenceJob"), 0x4E5454: (0x4772F0, 0x476F50, "UseJob"),
    0x4E5484: (None, NO_FOLLOWUP, "EndJob"), 0x4E592C: (None, NO_FOLLOWUP, "TrickReactionJob"),
    0x4E59A0: (None, NO_FOLLOWUP, "CallbackJob"), 0x4E5BB4: (0x47E500, NO_FOLLOWUP, "TimedWaitJob"),
}


def verify(path):
    e = Image(path, SHA, 0x400000)
    word = lambda a: struct.unpack_from("<I", e.data, a - e.base)[0]
    text = e.data[TEXT[0] - e.base:TEXT[1] - e.base]

    def callers(target):
        return [TEXT[0] + m.start() for m in re.finditer(b"[\xe8\xe9]", text)
                if m.start() + 5 <= len(text) and
                TEXT[0] + m.start() + 5 + struct.unpack_from("<i", text, m.start() + 1)[0] == target]

    # World::random and its three users; range(n) is next() % n.
    e.check(0x435810, bytes.fromhex("81c18c0000008b01ff6008"))
    if callers(0x435810) != [0x4385DC, 0x478637, 0x479090]:
        raise ValueError("World::random callers changed")
    e.table(0x4DC624, 0x419700, 0x419740, 0x419870, 0x419880, 0x4198A0)
    e.check(0x419870, bytes.fromhex("8b01ff500433d2f77424048bc2c20400"))
    # IdleJob: flag 1, priority 1, 360 ticks, range(2).
    e.check(0x479022, bytes.fromhex("b901000000884804894808"))
    e.check(0x47907B, bytes.fromhex("81c2680100003bd0"))
    e.check(0x47908C, bytes.fromhex("6a02"))
    e.table(0x4E555C + 8, 0x479040)
    if len(callers(0x479170)) != 1:
        raise ValueError("IdleJob is created in more than one place")

    # One slot per message in both sinks; every other slot is the empty stub in both.
    for slot in range(0x08, 0x194, 4):
        log, handler = word(0x4E0620 + slot), word(0x4E07B8 + slot)
        e.count += 2
        if slot in MESSAGES:
            if (log, handler) != MESSAGES[slot][:2]:
                raise ValueError(f"slot +{slot:x}: {log:#x}/{handler:#x}")
        elif log != IGNORED or handler not in (IGNORED, 0x442A60 if slot == 0x80 else IGNORED):
            raise ValueError(f"unexpected slot +{slot:x}: {log:#x}/{handler:#x}")
    e.check(IGNORED, bytes.fromhex("b001c20400"))  # mov al, 1; ret 4: accepted, no effect

    # Order owner +15 is the last argument of 472dc0; use-with, container and hideout pass 1.
    if callers(0x472DC0) != [0x43F95F, 0x43FC2C, 0x4403B2, 0x440687, 0x44145F, 0x44166B]:
        raise ValueError("472dc0 callers changed")
    e.check(0x472B77, bytes.fromhex("8a44242c884615"))
    e.check(0x440395, bytes.fromhex("6a0150"))
    e.check(0x44066A, bytes.fromhex("6a0052"))
    e.check(0x441438, bytes.fromhex("6a00"))
    e.check(0x441651, bytes.fromhex("6a0051"))
    # 43f5b0 keeps it in a local: 0, then 1 for flag 0x10 and for an unused 0x40.
    e.check(0x43F6B7, bytes.fromhex("c644242400"))
    e.check(0x43F6F1, bytes.fromhex("6a10"))
    e.check(0x43F73B, bytes.fromhex("c644242401"))
    e.check(0x43F825, bytes.fromhex("6a40"))
    e.check(0x43F8BF, bytes.fromhex("c644242401"))
    e.check(0x43F936, bytes.fromhex("8b4c2424"))
    e.check(0x43F93F, bytes.fromhex("5152"))
    e.check(0x43FC0C, bytes.fromhex("55"))
    e.check(0x47307D, bytes.fromhex("8a461584c0"))
    # Unknown behaviour name: the filter ends in "mov al, 1", the handler in no job.
    e.check(0x47D508, bytes.fromhex("b001"))
    for table, (run, interrupt, name) in JOBS.items():
        if run:
            e.table(table + 8, run)
        e.table(table + 12, interrupt, NO_TRIGGER, NEVER)
    e.check(NEVER, bytes.fromhex("32c0c21400"))
    e.check(NO_TRIGGER, bytes.fromhex("c21400"))
    return e.count


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    print(f"DISPATCH_B84_OK checks={verify(Path(sys.argv[1]))} messages={len(MESSAGES)} jobs={len(JOBS)}")

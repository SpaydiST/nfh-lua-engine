# Build 84 userdata: static PE verification

Reference: PE32 Build 84, SHA-256 `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`. Relocated addresses below use the preferred PE image base 0x400000. No native game code executed.

## Set awards and advancement

- `0x40c6fa–0x40c700` loads the set-vector begin via UserData +0x18 and adds 4, skipping index 0. The loop ends at UserData +0x1c. Each entry's set state is at +0x1c.
- `0x40c740–0x40c797` increments the eligible total per referenced level; state 0 decrements it again. The level state is at +0xc. States 3 and 4 increment the completed count, and state 4 also increments EBX, the perfect count.
- `0x40c799–0x40c7cd` requires completed == eligible for medals; perfect == eligible assigns set state 6 (gold). Both a truly empty member list and a list containing only illegal levels use zero/zero here.
- `0x40c860–0x40c889` tests perfect >= eligible−1 for state 5 (silver); `0x40c8af–0x40c8d0` tests perfect >= eligible−2 for state 4 (bronze). Below those tiers `0x40c8d5–0x40c8ec` assigns state 3 (finished) only if the previous state was playable (2). The upward medal branches test equality with the target state rather than taking max; medals can therefore be recalculated from inconsistent loaded data.
- `0x40c8fe–0x40c915` computes twice the completed count and sets CL to 1 if it is at least the eligible total. In the immediately following vector entry, `0x40c7f6–0x40c80c` applies state 2 to a locked set only while CL is set. `0x40c80f` clears the carry, so a newly unlocked set does not cause a second unlock in the same pass. Illegal sets also clear the carry through this branch.
- Vtable `0x4e70ac` slot +0x24 resolves to `0x40bdb0`. At `0x40be13–0x40be52`, changing a set to playable also changes each member still in locked state from 1 to 2; already finished, perfect and illegal levels retain their states.
- The pass follows vector order, not the nextset string. `0x40bbc0` appends new set records and stores nextset separately at record +8 (`0x40bcd2`). No nextset field is referenced from `0x40c6d0–0x40c915`.

This implements the verified state transitions, not every effect of the original routine. For example, the original retains a result string naming the last updated award set; the observed profile writer discards it. Run completion and best-score updating are the rebuilt host's interface rather than a verified original end-of-level ABI.

## Logical XML stream

- `0x40c3b6` calls `0x417270`, which puts 0xFEFF at the buffer and writes 2 bytes; in PE32 little endian this is FF FE.
- `0x40c3cc` calls `0x4172c0` with 1 and 0. Its wide literals at `0x4dc544/0x4dc540/0x4dc530` surround those decimal fragments to form `<?xml version="1.0"?>\r\n\r\n`. `0x4170d0` writes twice the WCHAR count and `0x417120` writes the wide string's byte span.
- Writer literals `0x4e71e4 / 0x4e71dc / 0x4e8788` decode to userdata, set, level. The root and final closing tag have CRLF. Each child has indentation 0x0009 (`0x4171a0 / 0x4dc528`) and closes with `/>\r\n` (`0x417460 / 0x4dc568`).
- `0x40c442` writes set name, `0x40c459` reads its state, `0x40c536` writes level name and `0x40c54f` reads its separate state field. The writer emits all sets before all levels in vector order. `0x40c5b6 / 0x40c5d1` load score +0x14 and quota +0x18; `0x4178a0 → 0x4141d0` formats decimal with a sign if negative. This former signed implementation wraps when negating INT32_MIN, so the diagnostic exporter rejects that input rather than claim parity for it.
- `0x40ce46 / 0x40cedf / 0x40cf78` confirm profile-reader score +0x14, reachable +0x10 and quota +0x18. Reader recognizes more metadata than the writer serializes.
- `0x417600` passes the original name through as a wide span, with no general XML escaping in the observed path. The diagnostic exporter rejects any name which would require it. The rebuilt v1 writer escapes names safely and has an explicit different schema.
- The PE first obtains a stream through UserData +0x24 interface slot +0x2c (`0x40c3a4`). These observations establish bytes supplied to that stream, not what the .ngh wrapper ultimately stores. NGH_TRACE.md covers the separate read-only migration path and its synthetic verification.

## Verification command

```sh
objdump -d -Mintel --start-address=0x40c6d0 --stop-address=0x40c920 game.exe
objdump -d -Mintel --start-address=0x40bdb0 --stop-address=0x40be90 game.exe
objdump -d -Mintel --start-address=0x40c350 --stop-address=0x40c624 game.exe
objdump -s --start-address=0x4dc520 --stop-address=0x4dc594 game.exe
```

Portable tests cover 625 combinations of four level states, vector ordering and carry barriers, zero eligible levels, inconsistent stored medals, and exact UTF-16LE output for a fixture including a surrogate pair. Those tests are against the reconstruction on Linux, not a game playthrough or a byte diff against an original save.

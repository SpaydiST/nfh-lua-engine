# Build 84: manual listing for the sole failed Ghidra export

Input SHA-256 `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
Ghidra 12.1.4 identifies the entry `0x40f2c0` and 241 bytes
(`0x40f2c0..0x40f3b0` inclusive), but the decompiler reports a low-level
memory range error. The native instructions are readable; the flow below
excludes SEH housekeeping and does not invent names or a normal C++ ABI.

- Caller `0x410003` in `0x40ff90` takes this branch when the event string
  reference at event+4 is null. The non-null sibling calls `0x40f1c0`.
- At entry the context is in EDI. Dispatch through `[EDI+0x1c]` slot
  `+0x28` with `-1` (`0x40f2d6..0x40f2de`).
- If `[EDI+0x10]` is non-null, obtain a temporary through `0x401dc0`;
  invoke a virtual slot `+0x1c` with the UTF-16 literal `wait` at
  `0x4e7db4`, release the temporary if non-null, then call slot
  `+0x0c` on `[EDI+0x10]` (`0x40f2e1..0x40f31f`).
- For a non-null `[EDI+0x14]`: call its slot `+0x0c`, reread, release
  through slot `+0x04` if still non-null, then clear the field
  (`0x40f322..0x40f33a`).
- Call `0x40f1a0` with ESI=EDI and EDX=0; this dispatches through
  `[ESI+0x18]` slots `+0x0c` and `+0x14`. Pass context and the
  stack argument to `0x409660` using the output pointer observed at
  `0x40f350..0x40f35d`. That function uses the constructor chain
  `0x409d50 → 0x4063d0` and `0x409110`.
- Retain the returned object if present, release the previous
  `[EDI+0x10]` if present and put the new reference there, release
  the final temporary, restore SEH, and `ret 4`.

This explains the call ordering and ownership at the missing address.
The runtime classes and full feature purpose are still unconfirmed.

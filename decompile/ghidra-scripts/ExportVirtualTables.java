import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Reference;
import java.io.*;
import java.nio.charset.StandardCharsets;

/** Export bounded candidate x86 vtables for a static GameLogic map. */
public class ExportVirtualTables extends GhidraScript {
  public void run() throws Exception {
    String[] args = getScriptArgs();
    if (args.length < 3 || (args.length - 1) % 2 != 0)
      throw new IllegalArgumentException("output path, then address/count pairs");
    Memory memory = currentProgram.getMemory();
    try (PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[0]), StandardCharsets.UTF_8))) {
      for (int n = 1; n < args.length; n += 2) {
        Address start = toAddr(args[n].replace("0x", ""));
        int count = Integer.parseInt(args[n + 1]);
        out.println("TABLE " + start + " requested_slots=" + count);
        for (Reference r : getReferencesTo(start))
          out.println("REF " + r.getFromAddress() + " " + getFunctionContaining(r.getFromAddress()));
        for (int i = 0; i < count; i++) {
          Address slot = start.add(i * 4L);
          long raw = Integer.toUnsignedLong(memory.getInt(slot));
          Address target = toAddr(String.format("%08x", raw));
          Function f = getFunctionAt(target);
          if (f == null && (memory.getBlock(target) == null || !memory.getBlock(target).isExecute())) break;
          out.println(String.format("SLOT +%03x %s -> %s %s bytes=%d", i * 4, slot, target,
            f == null ? "[unidentified code]" : f.getName(), f == null ? -1 : f.getBody().getNumAddresses()));
        }
        out.println();
      }
    }
  }
}

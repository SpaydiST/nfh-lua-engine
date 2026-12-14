import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Instruction;
import java.io.*;
import java.nio.charset.StandardCharsets;

public class DumpCodeWindows extends GhidraScript {
  public void run() throws Exception {
    String[] args = getScriptArgs();
    try (PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[0]), StandardCharsets.UTF_8))) {
      for (int i = 1; i < args.length; ++i) {
        Instruction at = getInstructionContaining(toAddr(args[i].replace("0x", "")));
        out.println("WINDOW " + args[i]);
        if (at == null) { out.println("[no instruction]"); continue; }
        for (int n = 0; n < 15 && at.getPrevious() != null; ++n) at = at.getPrevious();
        for (int n = 0; n < 32 && at != null; ++n, at = at.getNext()) out.println(at.getAddress() + " " + at);
      }
    }
  }
}

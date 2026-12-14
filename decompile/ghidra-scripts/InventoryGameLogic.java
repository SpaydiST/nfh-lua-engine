import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Reference;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

/** Export every identified function and its direct call/data-reference edges. */
public class InventoryGameLogic extends GhidraScript {
  public void run() throws Exception {
    String[] args = getScriptArgs();
    if (args.length != 1) throw new IllegalArgumentException("Output TSV path required");
    Listing listing = currentProgram.getListing();
    int count = 0;
    try (PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[0]), StandardCharsets.UTF_8))) {
      out.println("entry\tname\tbytes\tthunk\texternal\tcallees\tstrings");
      FunctionIterator iter = currentProgram.getFunctionManager().getFunctions(true);
      while (iter.hasNext()) {
        monitor.checkCancelled();
        Function f = iter.next();
        TreeSet<String> callees = new TreeSet<>();
        TreeSet<String> strings = new TreeSet<>();
        for (Function called : f.getCalledFunctions(monitor)) callees.add(called.getEntryPoint().toString());
        if (!f.isExternal()) {
          InstructionIterator inst = listing.getInstructions(f.getBody(), true);
          while (inst.hasNext()) {
            Instruction i = inst.next();
            for (Reference r : i.getReferencesFrom()) {
              if (!r.getReferenceType().isData()) continue;
              Data d = listing.getDataAt(r.getToAddress());
              if (d == null) continue;
              Object value = d.getValue();
              if (value instanceof String) {
                String s = ((String)value).replace('\t',' ').replace('\n',' ').replace('\r',' ');
                if (s.length() > 160) s = s.substring(0,160);
                strings.add(r.getToAddress()+":"+s);
              }
            }
          }
        }
        out.println(f.getEntryPoint()+"\t"+f.getName()+"\t"+f.getBody().getNumAddresses()+"\t"+
            f.isThunk()+"\t"+f.isExternal()+"\t"+String.join(",",callees)+"\t"+String.join(" | ",strings));
        count++;
      }
    }
    println("InventoryGameLogic: wrote "+count+" functions to "+args[0]);
  }
}

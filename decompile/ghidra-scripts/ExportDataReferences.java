import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import java.io.*;
import java.nio.charset.StandardCharsets;

public class ExportDataReferences extends GhidraScript {
  public void run() throws Exception {
    String[] args = getScriptArgs();
    try (PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[0]), StandardCharsets.UTF_8))) {
      for (int i = 1; i < args.length; ++i) {
        Address address = toAddr(args[i].replace("0x", ""));
        out.println("TARGET " + address);
        for (Reference ref : getReferencesTo(address)) {
          Function f = getFunctionContaining(ref.getFromAddress());
          out.println(ref.getFromAddress() + " " + ref.getReferenceType() + " " +
            (f == null ? "[outside identified function]" : f.getEntryPoint() + " " + f.getName()));
        }
      }
    }
  }
}

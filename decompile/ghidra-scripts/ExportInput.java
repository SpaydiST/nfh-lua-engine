// Run inside Ghidra; exports evidence without modifying the supplied executable.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class ExportInput extends GhidraScript {
 public void run() throws Exception {
  PrintWriter out = new PrintWriter(new File(getScriptArgs()[0]));
  DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
  Set<Function> selected = new LinkedHashSet<>();
  SymbolIterator syms = currentProgram.getSymbolTable().getAllSymbols(true);
  while(syms.hasNext()) {
   Symbol s=syms.next(); String n=s.getName();
   if(n.contains("DispatchMessage") || n.contains("GetAsyncKeyState") || n.contains("SetWindowLong")) {
    out.println("SYMBOL "+n+" "+s.getAddress());
    for(Reference r: getReferencesTo(s.getAddress())) {
     Function f=getFunctionContaining(r.getFromAddress());
     out.println("REF "+r.getFromAddress()+" "+f); if(f!=null) selected.add(f);
    }
   }
  }
  for(String a: new String[]{"004130a0","00420500","00421000","00461500","00401200"}) {
   Function f=getFunctionContaining(toAddr(a)); if(f!=null) selected.add(f);
  }
  // List functions and string references so later passes can target exactly the needed routines.
  FunctionIterator funcs=currentProgram.getFunctionManager().getFunctions(true);
  while(funcs.hasNext()) { Function f=funcs.next(); out.println("FUNCTION "+f.getEntryPoint()+" "+f.getName()+" "+f.getBody().getNumAddresses()); }
  for(Function f:selected) {
   out.println("\nDECOMPILE "+f.getEntryPoint()+" "+f.getName());
   DecompileResults res=di.decompileFunction(f,60,monitor);
   out.println(res.decompileCompleted()?res.getDecompiledFunction().getC():res.getErrorMessage());
  }
  out.close(); di.dispose();
 }
}

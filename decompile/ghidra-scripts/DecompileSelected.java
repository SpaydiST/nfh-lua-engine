import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class DecompileSelected extends GhidraScript {
 public void run() throws Exception {
  String[] args=getScriptArgs();
  PrintWriter out=new PrintWriter(new File(args[0]));
  DecompInterface di=new DecompInterface(); di.openProgram(currentProgram);
  Set<Function> functions=new LinkedHashSet<>();
  for(int i=1;i<args.length;i++) {
   if(args[i].startsWith("0x")) {
    var a=toAddr(args[i].substring(2)); Function f=getFunctionContaining(a); if(f==null && currentProgram.getMemory().getBlock(a)!=null && currentProgram.getMemory().getBlock(a).isExecute()) { disassemble(a); f=createFunction(a,null); } if(f!=null) functions.add(f);
    for(Reference r:getReferencesTo(a)) { out.println("XREF "+a+" FROM "+r.getFromAddress()+" "+getFunctionContaining(r.getFromAddress())); }
   } else {
    SymbolIterator syms=currentProgram.getSymbolTable().getSymbols(args[i]);
    while(syms.hasNext()) { var s=syms.next(); for(Reference r:getReferencesTo(s.getAddress())) { Function f=getFunctionContaining(r.getFromAddress()); if(f!=null) functions.add(f); } }
   }
  }
  for(Function f:functions) {
   out.println("\nFUNCTION "+f.getEntryPoint()+" "+f.getName()+" "+f.getBody());
   var res=di.decompileFunction(f,60,monitor);
   out.println(res.decompileCompleted()?res.getDecompiledFunction().getC():res.getErrorMessage());
   for(Function caller:f.getCallingFunctions(monitor)) out.println("CALLER "+caller.getEntryPoint()+" "+caller.getName());
   for(Function callee:f.getCalledFunctions(monitor)) out.println("CALLEE "+callee.getEntryPoint()+" "+callee.getName());
  }
  out.close(); di.dispose();
 }
}

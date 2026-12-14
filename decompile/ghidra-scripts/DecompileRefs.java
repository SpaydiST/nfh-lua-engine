import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class DecompileRefs extends GhidraScript {
 public void run() throws Exception {
  String[] args=getScriptArgs();
  PrintWriter out=new PrintWriter(new File(args[0]));
  DecompInterface di=new DecompInterface();di.openProgram(currentProgram);
  Set<Function> functions=new LinkedHashSet<>();
  for(int i=1;i<args.length;i++){
   var a=toAddr(args[i].replace("0x",""));
   Function own=getFunctionContaining(a);if(own!=null)functions.add(own);
   for(Reference r:getReferencesTo(a)){
    Function f=getFunctionContaining(r.getFromAddress());
    out.println("XREF "+a+" FROM "+r.getFromAddress()+" "+f);
    if(f!=null)functions.add(f);
   }
  }
  for(Function f:functions){
   out.println("\nFUNCTION "+f.getEntryPoint()+" "+f.getName()+" "+f.getBody());
   var res=di.decompileFunction(f,90,monitor);
   out.println(res.decompileCompleted()?res.getDecompiledFunction().getC():res.getErrorMessage());
   for(Function caller:f.getCallingFunctions(monitor))out.println("CALLER "+caller.getEntryPoint());
   for(Function callee:f.getCalledFunctions(monitor))out.println("CALLEE "+callee.getEntryPoint());
  }out.close();di.dispose();
 }
}

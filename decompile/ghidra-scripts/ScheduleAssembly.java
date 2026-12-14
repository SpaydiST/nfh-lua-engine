import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;
public class ScheduleAssembly extends GhidraScript {
 public void run() throws Exception {
  String[] args=getScriptArgs();try(PrintWriter out=new PrintWriter(args[0])){
   for(int i=1;i<args.length;i++){
    var a=toAddr(args[i]);Function f=getFunctionAt(a);if(f==null){disassemble(a);f=createFunction(a,null);}
    out.println("FUNCTION "+a+" "+f);
    if(f!=null)for(var it=currentProgram.getListing().getInstructions(f.getBody(),true);it.hasNext();){var ins=it.next();out.println(ins.getAddress()+" "+ins);}
    for(var ref:getReferencesTo(a)){if(!ref.getReferenceType().isCall())continue;out.println("CALLSITE "+ref.getFromAddress());var ins=getInstructionAt(ref.getFromAddress());for(int n=0;n<14&&ins!=null;n++)ins=ins.getPrevious();for(int n=0;n<17&&ins!=null;n++,ins=ins.getNext())out.println(ins.getAddress()+" "+ins);}
   }
  }
 }
}

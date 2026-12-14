import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class ExpandHelpers extends GhidraScript {
 void proto(long address,String convention,int count,boolean returnsVoid) throws Exception {
  Function f=getFunctionAt(toAddr(address));
  if(f==null){disassemble(toAddr(address));f=createFunction(toAddr(address),null);}
  f.setCallingConvention(convention);
  Parameter[] ps=new Parameter[count];
  for(int i=0;i<count;i++)ps[i]=new ParameterImpl("arg"+i,UnsignedIntegerDataType.dataType,currentProgram);
  f.replaceParameters(Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS,true,SourceType.USER_DEFINED,ps);
  f.setReturnType(returnsVoid?VoidDataType.dataType:UnsignedIntegerDataType.dataType,SourceType.USER_DEFINED);
 }
 public void run() throws Exception {
  proto(0x471040,"__cdecl",4,true);proto(0x4710d0,"__cdecl",4,true);proto(0x4711b0,"__cdecl",5,true);
  proto(0x471290,"__cdecl",2,false);proto(0x471350,"__cdecl",4,false);proto(0x4713d0,"__cdecl",3,false);
  proto(0x419180,"__thiscall",3,true);proto(0x42f250,"__thiscall",3,true);
  proto(0x46f1b0,"__cdecl",5,false);proto(0x46d930,"__thiscall",1,true);proto(0x46d9c0,"__cdecl",2,false);
  proto(0x473a20,"__cdecl",2,false);proto(0x473aa0,"__cdecl",2,false);
  proto(0x473670,"__cdecl",4,false);proto(0x473700,"__cdecl",6,false);proto(0x473790,"__cdecl",5,false);
  proto(0x43bda0,"__thiscall",2,false);proto(0x43be40,"__thiscall",1,false);proto(0x43bed0,"__thiscall",2,false);
  proto(0x434cc0,"__cdecl",3,false);proto(0x46b0b0,"__cdecl",2,false);proto(0x46b030,"__cdecl",3,false);
  proto(0x471940,"__cdecl",3,false);proto(0x472120,"__cdecl",5,false);
  proto(0x470f10,"__cdecl",5,false);proto(0x470e40,"__cdecl",5,false);
  proto(0x4432f0,"__thiscall",2,true);proto(0x42f020,"__thiscall",1,false);
  proto(0x43e5a0,"__thiscall",3,true);proto(0x43b570,"__thiscall",3,true);proto(0x441100,"__thiscall",3,true);proto(0x45aef0,"__thiscall",2,true);
  proto(0x4615d0,"__thiscall",1,false);proto(0x42df30,"__thiscall",0,true);
  proto(0x4125d0,"__cdecl",2,false);proto(0x4616c0,"__thiscall",1,false);
  proto(0x472120,"__cdecl",6,false);proto(0x472080,"__thiscall",3,false);
  proto(0x471d40,"__cdecl",3,false);proto(0x471ed0,"__cdecl",3,false);proto(0x471fd0,"__cdecl",2,false);
  proto(0x441750,"__thiscall",2,false);proto(0x4498e0,"__thiscall",1,false);proto(0x44bba0,"__thiscall",1,false);
  proto(0x459960,"__stdcall",2,false);proto(0x4599d0,"__stdcall",2,false);
  proto(0x473bf0,"__cdecl",1,false);proto(0x474de0,"__cdecl",3,false);proto(0x475070,"__cdecl",2,false);
  proto(0x472430,"__stdcall",1,true);proto(0x46d6d0,"__cdecl",2,false);
  proto(0x45b020,"__thiscall",2,true);proto(0x459c30,"__thiscall",2,true);
  proto(0x433030,"__thiscall",2,false);proto(0x4331b0,"__thiscall",2,false);
  proto(0x42f590,"__thiscall",1,false);proto(0x430030,"__thiscall",2,false);proto(0x42ec30,"__thiscall",1,false);
  proto(0x470e10,"__thiscall",1,false);proto(0x426ba0,"__thiscall",1,false);
  proto(0x435a10,"__cdecl",4,false);proto(0x471750,"__cdecl",3,false);proto(0x471c10,"__cdecl",5,false);
  proto(0x470e40,"__cdecl",4,true);proto(0x470fb0,"__cdecl",3,true);
  proto(0x41be70,"__thiscall",3,true);proto(0x418a00,"__thiscall",3,true);
  long[] runs={0x471940,0x471750,0x471c10,0x471470,0x4305b0,0x42f560,0x456290,0x470d10,0x470e40,0x4710d0,0x434d50,0x46af00,0x41be70,0x418a00,0x456350,0x4566a0,0x45b020,0x459c30,0x444ea0,0x443ce0,0x457d80,0x42b590};
  DecompInterface di=new DecompInterface();di.openProgram(currentProgram);
  String folder=getScriptArgs()[0];new File(folder).mkdirs();
  Set<Long> addresses=new LinkedHashSet<>();for(long a:runs)addresses.add(a);
  for(long a:addresses){if(a==0x473380)continue;Function f=getFunctionAt(toAddr(a));if(f==null){disassemble(toAddr(a));f=createFunction(toAddr(a),null);}if(f==null)continue;try{var res=di.decompileFunction(f,25,monitor);try(PrintWriter out=new PrintWriter(new File(folder,String.format("%08x.txt",a)))){out.println(res.decompileCompleted()?res.getDecompiledFunction().getC():res.getErrorMessage());}}catch(Exception ex){println("DECOMP FAILED "+Long.toHexString(a)+" "+ex);di.dispose();di=new DecompInterface();di.openProgram(currentProgram);}}
  di.dispose();
 }
}

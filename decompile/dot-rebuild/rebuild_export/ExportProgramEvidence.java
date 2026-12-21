// Exports decompiler evidence without changing the open program.
// @category Analysis
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import java.io.BufferedWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardOpenOption;

public class ExportProgramEvidence extends GhidraScript {
    private static String quoted(String value) {
        return value.replace("\\", "\\\\").replace("\t", "\\t").replace("\r", "\\r").replace("\n", "\\n");
    }
    private static void row(BufferedWriter writer, String... columns) throws Exception {
        for (int i=0; i<columns.length; i++) {
            if (i!=0) writer.write('\t');
            writer.write(quoted(columns[i]));
        }
        writer.newLine();
    }
    @Override public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 2 && args.length != 4)
            throw new IllegalArgumentException("Need NEW output directory, SHA-256, optional min and max VA in hexadecimal");
        if (!args[1].matches("[0-9A-Fa-f]{64}"))
            throw new IllegalArgumentException("Expected SHA-256 must be 64 hex digits");
        String actual = currentProgram.getExecutableSHA256();
        if (actual == null || !actual.equalsIgnoreCase(args[1]))
            throw new IllegalArgumentException("Executable SHA-256 mismatch; nothing exported");
        Address first = args.length==4?toAddr(args[2].replaceFirst("^0[xX]","")):null;
        Address last = args.length==4?toAddr(args[3].replaceFirst("^0[xX]","")):null;
        if(args.length==4 && (first==null || last==null || first.compareTo(last)>0))
            throw new IllegalArgumentException("Invalid address range");

        Path output=Path.of(args[0]);
        Files.createDirectory(output);
        Path functions=Files.createDirectory(output.resolve("functions"));
        DecompInterface decompiler=new DecompInterface();
        long attempted=0, completed=0, external=0;
        try (BufferedWriter index=Files.newBufferedWriter(output.resolve("functions.tsv"),StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW);
             BufferedWriter calls=Files.newBufferedWriter(output.resolve("calls.tsv"),StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW);
             BufferedWriter refs=Files.newBufferedWriter(output.resolve("references.tsv"),StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW)) {
            if(!decompiler.openProgram(currentProgram))
                throw new IllegalStateException("Could not open program in decompiler");
            row(index,"entry","name","compiler_spec","calling_convention","body_addresses","file","status","detail");
            row(calls,"caller","callee");
            row(refs,"function_entry","from","reference_type");
            for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                Address address=function.getEntryPoint();
                if(first!=null && (address.compareTo(first)<0 || address.compareTo(last)>0)) continue;
                var block=currentProgram.getMemory().getBlock(address);
                if(function.isExternal() || block==null || !block.isExecute()) { external++; continue; }
                attempted++;
                String key=address.toString();
                if(!key.matches("[0-9A-Fa-f]+"))
                    throw new IllegalStateException("Unsupported address space for text export");
                var result=decompiler.decompileFunction(function,40,monitor);
                monitor.checkCancelled();
                String file="", detail="";
                boolean ok=result.decompileCompleted() && result.getDecompiledFunction()!=null;
                if(ok) {
                    file=key+".c";
                    Files.writeString(functions.resolve(file),result.getDecompiledFunction().getC(),
                                      StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW);
                    completed++;
                } else {
                    detail=result.getErrorMessage()==null?"No decompilation":result.getErrorMessage();
                }
                row(index,key,function.getName(),currentProgram.getCompilerSpec().getCompilerSpecID().toString(),
                    String.valueOf(function.getCallingConventionName()),String.valueOf(function.getBody().getNumAddresses()),
                    file,ok?"ok":"failed",detail);
                for(Function callee:function.getCalledFunctions(monitor))
                    row(calls,key,callee.getEntryPoint().toString());
                var incoming=currentProgram.getReferenceManager().getReferencesTo(address);
                while(incoming.hasNext()) {
                    monitor.checkCancelled();
                    Reference reference=incoming.next();
                    row(refs,key,reference.getFromAddress().toString(),reference.getReferenceType().toString());
                }
            }
        } finally {
            decompiler.dispose();
        }
        if(attempted==0) throw new IllegalStateException("No functions matched");
        try(BufferedWriter done=Files.newBufferedWriter(output.resolve("FINISHED.tsv"),StandardCharsets.UTF_8,StandardOpenOption.CREATE_NEW)) {
            row(done,"sha256","image_base","language","attempted","decompiled","failed","external_skipped");
            row(done,actual,currentProgram.getImageBase().toString(),currentProgram.getLanguageID().toString(),
                String.valueOf(attempted),String.valueOf(completed),String.valueOf(attempted-completed),String.valueOf(external));
        }
    }
}

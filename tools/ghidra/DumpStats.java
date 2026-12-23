// Headless post-script: dump one line per function (address, size, calling
// convention, name) plus vftables and totals to the file given as arg 0.
// Named (non-FUN_) functions are the FID/EH-identified ones to exclude from
// the match budget. Names ApplyKnown gave (USER_DEFINED, IMPORTED) are of game
// functions, so those print as FUN_. A "function" that is a jump table is left
// out: as a row it would cut the switch off the function before it. See
// docs/recon.md "scope numbers".
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
public class DumpStats extends GhidraScript {
  private boolean isTable(ghidra.program.model.address.Address a) throws Exception {
    if (getInstructionAt(a) == null) return true;
    MemoryBlock t = currentProgram.getMemory().getBlock(".text");
    return t.contains(toAddr(getInt(a) & 0xffffffffL))
        && t.contains(toAddr(getInt(a.add(4)) & 0xffffffffL));
  }
  public void run() throws Exception {
    PrintWriter w = new PrintWriter(new FileWriter(getScriptArgs()[0]));
    FunctionManager fm = currentProgram.getFunctionManager();
    long n=0, bytes=0, thunks=0;
    for (Function f : fm.getFunctions(true)) {
      n++; if (f.isThunk()) { thunks++; continue; }
      if (isTable(f.getEntryPoint())) continue;
      long sz = f.getBody().getNumAddresses(); bytes += sz;
      SourceType src = f.getSymbol().getSource();
      String name = src == SourceType.USER_DEFINED || src == SourceType.IMPORTED
          ? "FUN_" + f.getEntryPoint() : f.getName();
      w.println(f.getEntryPoint()+"\t"+sz+"\t"+f.getCallingConventionName()+"\t"+name);
    }
    w.println("# functions="+n+" thunks="+thunks+" bytes="+bytes);
    long vt=0, named=0;
    for (Symbol s : currentProgram.getSymbolTable().getAllSymbols(false)) {
      String nm = s.getName();
      if (nm.contains("vftable")) { vt++; w.println("# VT\t"+s.getAddress()+"\t"+s.getName(true)); }
    }
    w.println("# vftables="+vt);
    MemoryBlock t = currentProgram.getMemory().getBlock(".text");
    w.println("# .text size="+t.getSize());
    w.close();
  }
}

// Headless pre-script: turn on analyzers that are off by default but matter
// for a relocation-stripped PE (Ghidra can't pointer-scan without relocs, so
// vtable-only-reachable code is missed without the aggressive finder), and
// turn off the one that finds uses of the exe's resources: nothing here reads
// them, and it starts a decompiler for every bit of code found, 0.2 s each.
//
// Arg 0, optional: known.tsv (tools/ghidra/prepare.py). Every start in it is
// made a function before analysis: first all of them as one byte, then their
// bodies, so a tail jump can't swallow the neighbour it jumps to.
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.io.File;
import java.nio.file.Files;
import java.util.*;

public class PreAnalysis extends GhidraScript {
  public void run() throws Exception {
    setAnalysisOption(currentProgram, "Aggressive Instruction Finder", "true");
    setAnalysisOption(currentProgram, "Non-Returning Functions - Discovered", "true");
    setAnalysisOption(currentProgram, "WindowsResourceReference", "false");
    String[] args = getScriptArgs();
    if (args.length > 0) seed(new File(args[0]));
  }

  private void seed(File known) throws Exception {
    FunctionManager fm = currentProgram.getFunctionManager();
    List<Address> starts = new ArrayList<>();
    for (String line : Files.readAllLines(known.toPath())) {
      String[] f = line.split("\t");
      if (f[0].equals("S")) starts.add(toAddr(Long.parseLong(f[1], 16)));
    }
    for (Address a : starts) {
      monitor.checkCancelled();
      if (getInstructionAt(a) == null) disassemble(a);
      if (fm.getFunctionAt(a) == null && getInstructionAt(a) != null && fm.getFunctionContaining(a) == null)
        fm.createFunction(null, a, new AddressSet(a), SourceType.DEFAULT);
    }
    int made = 0;
    for (Address a : starts) {
      monitor.checkCancelled();
      Function fn = fm.getFunctionAt(a);
      if (fn == null) continue;
      CreateFunctionCmd.fixupFunctionBody(currentProgram, fn, monitor);
      made++;
    }
    println("PreAnalysis: " + made + " of " + starts.size() + " known starts made functions");
  }
}

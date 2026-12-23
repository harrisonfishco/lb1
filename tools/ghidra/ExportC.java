// Decompile every game function src/ hasn't matched to <dir>/<addr8>.c, so it
// can be read without Ghidra (tools/brief.py points there). Library functions
// (FID/EH-named) and thunks are left out. Files of an earlier run go first.
// Args: known.tsv (tools/ghidra/prepare.py), output directory.
//@category LB1
import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.util.task.TaskMonitor;
import java.io.File;
import java.nio.file.Files;
import java.util.*;

public class ExportC extends GhidraScript {
  @Override
  public void run() throws Exception {
    String[] args = getScriptArgs();
    List<long[]> game = new ArrayList<>();
    Set<Address> matched = new HashSet<>();
    for (String line : Files.readAllLines(new File(args[0]).toPath())) {
      String[] f = line.split("\t");
      if (f[0].equals("R")) game.add(new long[] {Long.parseLong(f[1], 16), Long.parseLong(f[2], 16)});
      else if (f[0].equals("F") && !f[2].equals("0")) matched.add(toAddr(Long.parseLong(f[1], 16)));
    }
    File dir = new File(args[1]);
    dir.mkdirs();
    for (File old : dir.listFiles((d, n) -> n.endsWith(".c"))) Files.delete(old.toPath());

    List<Function> todo = new ArrayList<>();
    for (Function fn : currentProgram.getFunctionManager().getFunctions(true)) {
      long a = fn.getEntryPoint().getOffset();
      SourceType source = fn.getSymbol().getSource();
      boolean library = source == SourceType.ANALYSIS && !fn.getName().startsWith("FUN_");
      if (!fn.isThunk() && !library && !matched.contains(fn.getEntryPoint())
          && game.stream().anyMatch(r -> a >= r[0] && a < r[1]))
        todo.add(fn);
    }

    DecompileConfigurer configure = decompiler -> {
      DecompileOptions options = new DecompileOptions();
      options.grabFromProgram(currentProgram);
      decompiler.setOptions(options);
    };
    DecompilerCallback<Boolean> callback = new DecompilerCallback<>(currentProgram, configure) {
      @Override
      public Boolean process(DecompileResults results, TaskMonitor m) throws Exception {
        Function fn = results.getFunction();
        DecompiledFunction c = results.getDecompiledFunction();
        String body = c != null ? c.getC() : "// decompiler: " + results.getErrorMessage() + "\n";
        String head = "// " + fn.getEntryPoint() + "  " + fn.getName(true) + "  (Ghidra pseudo-C: a reading aid, not source)\n";
        Files.writeString(new File(dir, fn.getEntryPoint() + ".c").toPath(), head + body);
        return c != null;
      }
    };
    try {
      List<Boolean> done = ParallelDecompiler.decompileFunctions(callback, todo, monitor);
      println("ExportC: " + done.stream().filter(Boolean::booleanValue).count() + " of " + todo.size()
          + " functions decompiled to " + dir);
    } finally {
      callback.dispose();
    }
  }
}

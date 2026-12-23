// Give every matched function of src/ exactly the bytes it compiles to: a
// function ghidra found inside that range is none (catch and unwind funclets
// are, and keep their bytes), and no neighbour may reach into it. Re-runnable.
// Arg 0: known.tsv (tools/ghidra/prepare.py).
//@category LB1
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.io.File;
import java.nio.file.Files;
import java.util.*;

public class FixBounds extends GhidraScript {
  @Override
  public void run() throws Exception {
    FunctionManager fm = currentProgram.getFunctionManager();
    int fixed = 0, removed = 0, failed = 0;
    for (String line : Files.readAllLines(new File(getScriptArgs()[0]).toPath())) {
      monitor.checkCancelled();
      String[] f = line.split("\t");
      if (!f[0].equals("F") || f[2].equals("0")) continue;
      Address lo = toAddr(Long.parseLong(f[1], 16));
      AddressSet body = new AddressSet(lo, lo.add(Long.parseLong(f[2]) - 1));
      try {
        if (getInstructionAt(lo) == null) disassemble(lo);
        List<Function> over = new ArrayList<>();
        fm.getFunctionsOverlapping(body).forEachRemaining(over::add);
        for (Function o : over) {
          Address at = o.getEntryPoint();
          if (at.equals(lo)) continue;
          if (!body.contains(at)) {
            o.setBody(o.getBody().subtract(body));
          } else if (o.getName().startsWith("Catch") || o.getName().startsWith("Unwind@")) {
            body.delete(o.getBody());
          } else {
            fm.removeFunction(at);
            removed++;
          }
        }
        Function fn = fm.getFunctionAt(lo);
        if (fn == null) fm.createFunction(null, lo, body, SourceType.DEFAULT);
        else if (!fn.getBody().hasSameAddresses(body)) fn.setBody(body);
        else continue;
        fixed++;
      } catch (Exception e) {
        println("FixBounds: " + lo + ": " + e.getMessage());
        failed++;
      }
    }
    println("FixBounds: resized " + fixed + ", removed " + removed + " inside them, failed " + failed);
  }
}

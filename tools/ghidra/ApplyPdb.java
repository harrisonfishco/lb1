// Apply types.pdb (tools/ghidra/prepare.py) to types.dll, imported with
// -noanalysis. Instead of the PDB Universal analyzer, whose only class layout
// (members only) never finishes on a class derived from one holding a 1 MB
// array (ShaderManagerHLSL).
// Args: types.pdb.
//@category LB1
import ghidra.app.script.GhidraScript;
import ghidra.app.util.bin.format.pdb2.pdbreader.*;
import ghidra.app.util.importer.MessageLog;
import ghidra.app.util.pdb.pdbapplicator.*;
import java.io.File;

public class ApplyPdb extends GhidraScript {
  @Override
  public void run() throws Exception {
    PdbApplicatorOptions options = new PdbApplicatorOptions();
    options.setCompositeLayout(ObjectOrientedClassLayout.CLASS_HIERARCHY);
    MessageLog log = new MessageLog();
    try (AbstractPdb pdb = PdbParser.parse(new File(getScriptArgs()[0]), new PdbReaderOptions(), monitor)) {
      pdb.deserialize();
      new DefaultPdbApplicator(pdb, currentProgram, currentProgram.getDataTypeManager(),
          currentProgram.getImageBase(), options, monitor, log).applyNoAnalysisState();
    }
    int signed = 0;
    for (var f : currentProgram.getFunctionManager().getFunctions(true))
      if (f.getSignatureSource() != ghidra.program.model.symbol.SourceType.DEFAULT) signed++;
    println("ApplyPdb: " + signed + " functions with a prototype");
    if (signed == 0) throw new IllegalStateException("no prototypes from the PDB:\n" + log);
  }
}

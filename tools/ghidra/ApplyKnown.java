// Apply what the repo knows to the current program: names, class namespaces,
// prototypes and global types from src/, then Mac and saga-pc names for the
// functions src/ doesn't have (_hint on weak pairings). src/ names are
// USER_DEFINED and win over everything; the others are IMPORTED and only
// replace a FUN_ name or an earlier run's, so your own renames stay.
// Args: known.tsv (tools/ghidra/prepare.py), and the project path of the
// analysed types.dll whose prototypes and types to copy. Re-runnable.
//@category LB1
import ghidra.app.script.GhidraScript;
import ghidra.framework.model.DomainFile;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.listing.Function.FunctionUpdateType;
import ghidra.program.model.symbol.*;
import java.io.File;
import java.nio.file.Files;
import java.util.*;

public class ApplyKnown extends GhidraScript {
  private Program types;
  private final Map<DataType, DataType> copied = new HashMap<>();
  private int named, prototypes, globals, typed, hints, missing, failed;

  @Override
  public void run() throws Exception {
    String[] args = getScriptArgs();
    List<String[]> rows = new ArrayList<>();
    for (String line : Files.readAllLines(new File(args[0]).toPath())) rows.add(line.split("\t", -1));
    DomainFile file = state.getProject().getProjectData().getFile(args[1]);
    if (file == null) throw new IllegalArgumentException("no " + args[1] + " in the project");
    types = (Program) file.getReadOnlyDomainObject(this, DomainFile.DEFAULT_VERSION, monitor);
    try {
      TreeSet<Long> data = new TreeSet<>();
      for (String[] f : rows) if (f[0].equals("G")) data.add(Long.parseLong(f[1], 16));
      for (String[] f : rows) {
        monitor.checkCancelled();
        try {
          switch (f[0]) {
            case "F" -> function(toAddr(Long.parseLong(f[1], 16)), f[3], f[4]);
            case "N" -> other(toAddr(Long.parseLong(f[1], 16)), f[2].equals("1"), f[3], f[4]);
            case "G" -> {
              long at = Long.parseLong(f[1], 16);
              global(toAddr(at), data.higher(at), f[2], f[3]);
            }
            default -> {}
          }
        } catch (Exception e) {
          println("ApplyKnown: " + f[1] + ": " + e.getMessage());
          failed++;
        }
      }
    } finally {
      types.release(this);
    }
    println("ApplyKnown: " + named + " src names, " + prototypes + " prototypes, " + globals + " globals ("
        + typed + " typed), " + hints + " other names, " + missing + " without a function, " + failed + " failed");
  }

  private Function at(Address a) {
    Function fn = currentProgram.getFunctionManager().getFunctionAt(a);
    if (fn == null) missing++;
    return fn;
  }

  private void function(Address a, String dll, String name) throws Exception {
    Function fn = at(a);
    if (fn == null) return;
    Function from = dll.equals("-") ? null : types.getFunctionManager().getFunctionAt(inTypes(dll));
    if (from != null && from.getSignatureSource() == SourceType.DEFAULT) from = null;
    rename(fn, name, "", SourceType.USER_DEFINED,
        from != null && "__thiscall".equals(from.getCallingConventionName()));
    named++;
    if (from == null) return;
    List<Variable> params = new ArrayList<>();
    for (Parameter p : from.getParameters()) {
      DataType t = copy(p.getDataType()); // `this` too: Ghidra types it by the class's struct
      if (!p.isAutoParameter()) params.add(new ParameterImpl(p.getName(), t, currentProgram));
    }
    fn.updateFunction(from.getCallingConventionName(),
        new ReturnParameterImpl(copy(from.getReturnType()), currentProgram), params,
        FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS, true, SourceType.USER_DEFINED);
    fn.setVarArgs(from.hasVarArgs());
    prototypes++;
  }

  private void other(Address a, boolean weak, String name, String comment) throws Exception {
    Function fn = at(a);
    if (fn == null || fn.isThunk()) return;
    SourceType source = fn.getSymbol().getSource();
    if (source != SourceType.DEFAULT && source != SourceType.IMPORTED) return;
    rename(fn, name, weak ? "_hint" : "", SourceType.IMPORTED, "__thiscall".equals(fn.getCallingConventionName()));
    fn.setComment(comment + (weak ? "  (hint: verify against the code)" : ""));
    hints++;
  }

  private void global(Address a, Long next, String dll, String name) throws Exception {
    if (currentProgram.getFunctionManager().getFunctionContaining(a) != null) return;
    List<String> parts = split(name);
    currentProgram.getSymbolTable()
        .createLabel(a, parts.get(parts.size() - 1), namespace(parts, SourceType.USER_DEFINED), SourceType.USER_DEFINED)
        .setPrimary();
    globals++;
    if (dll.equals("-")) return;
    Data from = types.getListing().getDefinedDataAt(inTypes(dll));
    if (from == null) return;
    int length = from.getLength();
    Address end = a.add(length - 1);
    if (next != null && end.getOffset() >= next) return;
    Listing listing = currentProgram.getListing();
    if (!currentProgram.getMemory().contains(a, end) || listing.getInstructions(new AddressSet(a, end), true).hasNext())
      return;
    DataType t = copy(from.getDataType());
    listing.clearCodeUnits(a, end, false);
    if (t.getLength() > 0) listing.createData(a, t);
    else listing.createData(a, t, length);
    typed++;
  }

  private Address inTypes(String hex) {
    return types.getAddressFactory().getDefaultAddressSpace().getAddress(Long.parseLong(hex, 16));
  }

  private DataType copy(DataType t) {
    return copied.computeIfAbsent(t,
        d -> currentProgram.getDataTypeManager().resolve(d, DataTypeConflictHandler.REPLACE_HANDLER));
  }

  private void rename(Function fn, String name, String suffix, SourceType source, boolean method) throws Exception {
    List<String> parts = split(name);
    Namespace ns = namespace(parts, source);
    if (method && !ns.isGlobal() && !(ns instanceof GhidraClass))
      ns = currentProgram.getSymbolTable().convertNamespaceToClass(ns);
    fn.getSymbol().setNameAndNamespace(parts.get(parts.size() - 1) + suffix, ns, source);
  }

  private Namespace namespace(List<String> parts, SourceType source) throws Exception {
    SymbolTable st = currentProgram.getSymbolTable();
    Namespace ns = currentProgram.getGlobalNamespace();
    for (String part : parts.subList(0, parts.size() - 1)) {
      Namespace n = st.getNamespace(part, ns);
      ns = n != null ? n : st.createNameSpace(ns, part, source);
    }
    return ns;
  }

  /** "A<B::C>::f" -> ["A<B::C>", "f"]; Ghidra names can't hold spaces. */
  private static List<String> split(String name) {
    name = name.replaceAll("\\s+", "_");
    List<String> parts = new ArrayList<>();
    int depth = 0, from = 0;
    for (int i = 0; i + 1 < name.length(); i++) {
      char c = name.charAt(i);
      if (c == '<') depth++;
      else if (c == '>') depth--;
      else if (c == ':' && name.charAt(i + 1) == ':' && depth <= 0) {
        parts.add(name.substring(from, i));
        from = i + 2;
        i++;
      }
    }
    parts.add(name.substring(from));
    return parts;
  }
}

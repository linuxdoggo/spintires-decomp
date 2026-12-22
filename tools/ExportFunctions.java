// Export Ghidra's inferred pseudocode and direct call graph, keyed by RVA.
// @category Spintires
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.ConcurrentHashMap;
import java.util.stream.Collectors;
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.app.decompiler.parallel.*;
import ghidra.program.model.listing.Function;
import ghidra.util.task.TaskMonitor;

public class ExportFunctions extends GhidraScript {
    private String rva(Function f) {
        return String.format("%08x", f.getEntryPoint().subtract(currentProgram.getImageBase()));
    }

    @Override public void run() throws Exception {
        Path out = Path.of(getScriptArgs()[0]);
        Path dir = Files.createDirectories(out.resolve("pseudocode"));
        List<Function> functions = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!f.isExternal()) functions.add(f);
        }
        Map<String,String> status = new ConcurrentHashMap<>();
        DecompilerCallback<Boolean> callback = new DecompilerCallback<>(currentProgram, d -> {
            d.toggleCCode(true);
            d.toggleSyntaxTree(false);
            d.setSimplificationStyle("decompile");
        }) {
            @Override public Boolean process(DecompileResults r, TaskMonitor m) throws Exception {
                String key = rva(r.getFunction());
                DecompiledFunction decompiled = r.getDecompiledFunction();
                if (!r.decompileCompleted() || decompiled == null) {
                    status.put(key, "failed: " + r.getErrorMessage());
                    return false;
                }
                Files.writeString(dir.resolve(key + ".c"), decompiled.getC());
                status.put(key, "ok");
                return true;
            }
        };
        callback.setTimeout(90);
        List<Function> pending = new ArrayList<>();
        Map<String,String> failures = new HashMap<>();
        Map<String,Long> previousSizes = new HashMap<>();
        if (Files.exists(out.resolve("functions.tsv"))) {
            for (String line : Files.readAllLines(out.resolve("functions.tsv"))) {
                var row = line.split("\t",-1);
                if (row.length >= 5 && !row[0].equals("rva")) previousSizes.put(row[0],Long.parseLong(row[3]));
                if (row.length >= 5 && row[4].startsWith("failed:")) failures.put(row[0], row[4]);
            }
        }
        for (Function f : functions) {
            String key = rva(f);
            if (getScriptArgs().length > 1 && getScriptArgs()[1].equals("incremental")
                    && previousSizes.getOrDefault(key,-1L)==f.getBody().getNumAddresses()
                    && Files.isRegularFile(dir.resolve(key + ".c"))) {
                status.put(key, "ok");
            } else if (getScriptArgs().length > 1 && getScriptArgs()[1].equals("incremental")
                    && Files.isRegularFile(out.resolve("manual").resolve(key + ".c"))) {
                status.put(key, "manual");
            } else if (getScriptArgs().length > 1 && getScriptArgs()[1].equals("incremental")
                    && failures.containsKey(key)) {
                status.put(key, failures.get(key));
            } else {
                pending.add(f);
            }
        }
        try {
            ParallelDecompiler.decompileFunctions(callback, pending, monitor);
        } finally {
            callback.dispose();
        }
        int ok = 0;
        try (var index = Files.newBufferedWriter(out.resolve("functions.tsv"));
             var bodies = Files.newBufferedWriter(out.resolve("ranges.tsv"))) {
            var base = currentProgram.getImageBase();
            bodies.write("rva\tbegin\tend_exclusive\n");
            index.write("rva\taddress\tname\tbytes\tstatus\tcallees\theuristic\n");
            for (Function f : functions) {
                monitor.checkCancelled();
                String key = rva(f);
                String result = status.getOrDefault(key, "missing").replaceAll("[\\t\\r\\n]", " ");
                for (var range : f.getBody().getAddressRanges()) {
                    bodies.write(String.format("%s\t%08x\t%08x\n", key,
                        range.getMinAddress().subtract(base), range.getMaxAddress().subtract(base)+1));
                }
                if (result.equals("ok")) ok++;
                String calls = f.getCalledFunctions(monitor).stream()
                    .filter(c -> !c.isExternal()).map(this::rva).sorted().collect(Collectors.joining(","));
                index.write(String.join("\t", key, f.getEntryPoint().toString(), f.getName(true),
                    Long.toString(f.getBody().getNumAddresses()), result, calls,
                    f.getComment()!=null && f.getComment().startsWith("Heuristic entry:") ? "1" : "0") + "\n");
            }
        }
        println("Pseudocode: " + ok + " of " + functions.size() + " recognized internal functions");
    }
}

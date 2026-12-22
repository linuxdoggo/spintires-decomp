// Recover virtual dispatch targets that auto-analysis missed.
// @category Spintires
import java.nio.file.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;

public class SeedFunctions extends GhidraScript {
    @Override public void run() throws Exception {
        int created=0, unresolved=0;
        for (String line : Files.readAllLines(Path.of(getScriptArgs()[0]))) {
            monitor.checkCancelled();
            var fields = line.split("\t", -1);
            var address = toAddr(Long.parseLong(fields[0], 16));
            var function = getFunctionAt(address);
            boolean afterRet=fields[1].equals("after_ret");
            boolean candidate=fields[1].equals("candidate") || afterRet;
            if (function == null && getFunctionContaining(address) == null) {
                if (afterRet) {
                    var prev=getInstructionBefore(address);
                    if (prev==null || !prev.getMaxAddress().next().equals(address) ||
                        !prev.getMnemonicString().equalsIgnoreCase("RET")) continue;
                }
                if (getInstructionAt(address) == null) disassemble(address);
                if (getInstructionAt(address) != null) function = createFunction(address, null);
                if (function != null) {
                    if (candidate) function.setComment(afterRet ?
                        "Heuristic entry: aligned gap between returns" :
                        "Heuristic entry: INT3 padding and 16-byte alignment");
                    created++;
                }
            }
            if (function == null) {
                println("Unresolved target: " + address);
                unresolved++;
            } else if (!fields[1].isEmpty() && !candidate) {
                function.setName(fields[1], SourceType.USER_DEFINED);
            }
        }
        println("Created " + created + " functions; " + unresolved + " unresolved");
    }
}

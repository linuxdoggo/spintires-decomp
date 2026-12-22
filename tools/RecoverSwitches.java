// Recover local x86 jump tables which lack a visible index guard.
// @category Spintires
import java.nio.file.*;
import java.util.*;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.pcode.JumpTable;
import ghidra.program.model.symbol.*;

public class RecoverSwitches extends GhidraScript {
    @Override public void run() throws Exception {
        var base=currentProgram.getImageBase();
        Map<Integer,Integer> switches=new TreeMap<>();
        Map<Integer,Integer> guarded=new TreeMap<>();
        if (currentProgram.getName().equals("SpinTires.exe")) {
            // Twelve variants share a 13-entry dispatch ending at the
            // following aligned function. Index is already in EAX on entry.
            for (int entry : new int[]{0x178460,0x1787c0,0x178b50,0x178e80,
                    0x1791b0,0x1794e0,0x179830,0x179ba0,0x179ed0,0x17a200,
                    0x17a540,0x17a870}) switches.put(entry+12,13);
            switches.put(0x70de06,9);
            switches.put(0x63717a,8);
            switches.put(0x638100,17);
            // These have range checks (some via a second byte-index table).
            // The decompiler can already infer their case labels. Only the
            // listing's function body and call graph need the branch edges.
            int[][] tables={{0x4da7bd,4},{0x3ea727,4},{0x642ac3,91},{0x642d14,40},
                {0x642e33,54},{0x642fa6,29},{0x6428c8,14},{0x642978,7},{0x6429d8,18},
                {0x4370fa,5},{0x53ebb5,3},{0x4bcc08,5},{0x42d18a,5},{0x1c2d37,3},
                {0x638d46,4},{0x421cc7,5},{0x41cbb9,5},{0x41c9f1,5},{0x49c9a8,11},
                {0x63b7f6,4},{0x639216,8},{0x640aa8,17},{0x495a6c,4},{0x6409ff,5},
                {0x6379a8,4},{0x3a81e7,2}};
            for(var item:tables) guarded.put(item[0],item[1]);
            switches.putAll(guarded);
        } else if (currentProgram.getName().equals("Game.dll")) {
            // Nested key dispatch: 0x21 through 0x28 inclusive.
            switches.put(0xdee18,8);
        } else throw new IllegalArgumentException("Unexpected module");
        List<String> rows=new ArrayList<>();
        rows.add("function\tbranch\ttable\tcase_index\ttarget");
        for(var pair:switches.entrySet()) {
            var branch=base.add(pair.getKey());
            var instr=getInstructionAt(branch);
            var f=getFunctionContaining(branch);
            if(f==null || instr==null || !instr.getFlowType().isComputed() ||
                    !instr.getFlowType().isJump() || instr.getLength()!=7 ||
                    getByte(branch)!=(byte)0xff || getByte(branch.add(1))!=0x24 ||
                    (getByte(branch.add(2))&0xc7)!=0x85)
                throw new IllegalArgumentException("Unexpected switch "+branch);
            var table=toAddr(Integer.toUnsignedLong(getInt(branch.add(3))));
            var targets=new ArrayList<Address>();
            for(int i=0;i<pair.getValue();++i) {
                var target=toAddr(Integer.toUnsignedLong(getInt(table.add(i*4))));
                if(target.compareTo(branch)<=0 || target.compareTo(table)>=0)
                    throw new IllegalArgumentException("Nonlocal destination "+target);
                var owner=getFunctionContaining(target);
                if(owner!=null && !owner.equals(f)) throw new IllegalStateException("Conflict "+target);
                if(getInstructionAt(target)==null) disassemble(target);
                if(getInstructionAt(target)==null) throw new IllegalStateException("Cannot decode "+target);
                targets.add(target);
                rows.add(String.format("%08x\t%08x\t%08x\t%d\t%08x",f.getEntryPoint().subtract(base),
                    pair.getKey(),table.subtract(base),i,target.subtract(base)));
            }
            if(targets.stream().allMatch(t -> f.getBody().contains(t))) continue;
            for(var target:new LinkedHashSet<>(targets))
                instr.addOperandReference(0,target,RefType.COMPUTED_JUMP,SourceType.USER_DEFINED);
            if(!guarded.containsKey(pair.getKey())) new JumpTable(branch,targets,true,0).writeOverride(f);
            CreateFunctionCmd.fixupFunctionBody(currentProgram,f,monitor);
            for(var target:targets) if(!f.getBody().contains(target))
                throw new IllegalStateException("Missing destination "+target);
        }
        Files.write(Path.of(getScriptArgs()[0]),rows);
        println("Validated "+switches.size()+" switch tables");
    }
}

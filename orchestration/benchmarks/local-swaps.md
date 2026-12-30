# Offline replay of declaration order changes

The [model proposal experiment](deepseek-flash-batch.md) suggested trying
a narrow local transformation before paying for another turn. We used the
two original Low reconstructions of the [medium set](deepseek-flash-medium.md)
and one Low [leaf set](deepseek-flash-leaves.md). The rule was designed
after seeing the winning edit. This is a regression fixture for the pipeline,
not a measurement of generalization to unseen functions.

Python read the Ghidra export, checked ownership and built private trial
units with MSVC9. We used the original flags (no SSE2 for medium only).
The rule swaps adjacent unsigned locals computed from one unsigned
parameter. It skips exact functions. Both medium sources produced one
candidate each. No model requests were made.

| Input | Initial exact bytes | After swaps | Packed index objdiff |
| --- | ---: | ---: | --- |
| Leaves | 84/84 | 84/84 | No eligible misses |
| Medium A | 149/311 | 221/311 | 54.8% → 100% |
| Medium B | 149/311 | 149/311 | 54.8% → 83.4% |

An independent raw object comparison with the retail executable confirmed
the four exact functions on A and three on B. A reproduced the earlier
gate-tested candidate file byte for byte. The accumulator remained at
88.9%. No new full gate was run and no source was integrated.

See the [command examples](../README.md#fresh-reconstruction-and-local-permutations).
Next, measure the rule on new inputs and include the cost of extra builds.

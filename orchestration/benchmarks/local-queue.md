# Two live batches and a recovery check

The [local queue example](../README.md#run-the-local-queue) ran against
base revision bb26e5a with the runner changes in the working tree.
Two sequential Albedo ACP sessions used opencode-go/deepseek-v4.1-flash
at Low on SpinTires.exe with no_sse2. Each session made one turn and
one title request. Both attempts reached review.

| Batch | Raw exact addresses | Misses | Raw bytes | Tokens including title |
| --- | --- | --- | ---: | ---: |
| 1 | 005b7270, 005bbee0 | 005bc7a0 | 59 / 98 | 22,775 |
| 2 | 005c0800 | 005c0820, 005c0cd0 | 26 / 61 | 18,344 |

Albedo recorded 29,675 input tokens and 11,444 output tokens including
10,166 reasoning tokens. Cached input was zero. The four requests summed
to 0.01358118 counted USD in provider accounting. No direct quota or
billing change was measured. These six small functions exercise the
workflow. They provide no estimate of success on harder targets.

For recovery, a disposable database copy had the first attempt returned
to claimed with its session, folder and reply intact. With worker.run
disabled, recovery verified idle status, compiled again and reproduced
the scores and usage. This simulates interruption after reply capture.
It does not test power loss during a prompt. All results remain local
trial artifacts pending human review.

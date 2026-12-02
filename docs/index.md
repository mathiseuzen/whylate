# Documentation: whylate / qnx-rt-watchdog

This documentation is both the **technical reference** of the tool and a **course**: it starts from zero (what is real time? what is QNX? why C?) and builds up to the design of the tool.

> **Project status.** What exists today is `rt_test`, a jitter measurement program (step 1). The `whylate` tool itself (explaining missed deadlines) is **planned, not implemented**. Each page says clearly what is real and what is planned.

## Reading path

| # | Page | You learn | Level |
|---|------|-----------|-------|
| 1 | [Real-time concepts](01-real-time.md) | period, deadline, jitter, priorities, preemption, SCHED_FIFO | beginner |
| 2 | [QNX](02-qnx.md) | microkernel, Neutrino, SDP, instrumented kernel, host vs target | beginner |
| 3 | [C and compilation](03-c-and-compilation.md) | compiled vs interpreted, cross-compilation, why C here | beginner |
| 4 | [How `rt_test` works](04-rt-test.md) | the measurement method and its design choices | intermediate |
| 5 | [Build and run](05-build-and-run.md) | the toolchain, the VM, the workflow | practical |
| 6 | [whylate architecture](06-whylate-architecture.md) | kernel tracing and root-cause analysis (planned) | advanced |
| 7 | [Glossary](glossary.md) | every term | reference |

## Repository map

```
qnx-rt-watchdog/
├── README.md              short pitch of the whylate idea
├── docs/                  this documentation
├── run.bat                Windows script: build, start the VM, copy and run
├── target/
│   ├── Makefile           build with qcc (x86_64 cross-compilation)
│   └── src/rt_test.c      jitter measurement program (step 1)
└── .vscode/               VS Code + QNX extension configuration
```

## Conventions

- **Host** = your Windows PC, where you write and build. **Target** = the QNX machine (here a QEMU VM) where the program runs.
- `µs` = microsecond (10⁻⁶ s), `ms` = millisecond (10⁻³ s), `ns` = nanosecond (10⁻⁹ s).
- Output values shown in examples are **illustrative** unless stated otherwise.

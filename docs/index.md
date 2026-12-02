# Documentation: whylate

This documentation is both the **technical reference** of the tool and a **course**: it starts from zero (what is real time? what is QNX? why C?) and builds up to the design of the tool.

> **Project status.** What exists today is the `whylate` command-line tool. Its working commands are `whylate list` and `whylate list --threads` (process and per-thread listing on the QNX target, verified on the VM as root; the thread output matches `pidin`). A test program, `rt_demo`, is built alongside it; it compiles but is not yet run on the VM. Explaining missed deadlines, the analysis at the heart of the project, is **planned, not implemented**. Each page says clearly what is real and what is planned.

## Reading path

| # | Page | You learn | Level |
|---|------|-----------|-------|
| 1 | [Real-time concepts](01-real-time.md) | period, deadline, jitter, priorities, preemption, SCHED_FIFO | beginner |
| 2 | [QNX](02-qnx.md) | microkernel, Neutrino, SDP, instrumented kernel, host vs target | beginner |
| 3 | [C and compilation](03-c-and-compilation.md) | compiled vs interpreted, cross-compilation, why C here | beginner |
| 4 | [The whylate CLI](04-whylate-cli.md) | command-line interface, process and thread listing through `/proc` and `devctl`, thread states, root, `pidin` | intermediate |
| 5 | [Build and run](05-build-and-run.md) | the toolchain, the VM, the workflow, opening a root shell on the VM, the `rt_demo` test program | practical |
| 6 | [whylate architecture](06-whylate-architecture.md) | kernel tracing and root-cause analysis (planned) | advanced |
| 7 | [Glossary](glossary.md) | every term | reference |

## Repository map

```
whylate/
├── README.md              short pitch of the whylate idea
├── docs/                  this documentation
├── run.bat                Windows script: build, start the VM, copy and run
├── target/
│   ├── Makefile           build whylate and rt_demo with qcc (x86_64 cross-compilation)
│   └── src/
│       ├── main.c         command-line parsing and commands (list, list --threads, help, version)
│       ├── process.c/.h   process and thread listing through /proc and devctl
│       └── rt_demo.c      periodic SCHED_FIFO test program: PASS/FAIL, optional --stress
└── .vscode/               VS Code + QNX extension configuration
```

## Conventions

- **Host** = your Windows PC, where you write and build. **Target** = the QNX machine (here a QEMU VM) where the program runs.
- `µs` = microsecond (10⁻⁶ s), `ms` = millisecond (10⁻³ s), `ns` = nanosecond (10⁻⁹ s).
- Output values shown in examples are **illustrative** unless stated otherwise.

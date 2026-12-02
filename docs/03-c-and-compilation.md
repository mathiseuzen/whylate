# 3. C and compilation

## 3.1 Compiled vs interpreted

A processor only understands **machine code**. A high-level language must be translated.

| | **Compiled** (C, C++, Rust) | **Interpreted** (Python, JavaScript) |
|---|---|---|
| Translation | **before** running, once, by a *compiler* | **while** running, by an *interpreter* |
| Result | a standalone **executable** | source code + an interpreter needed |
| Speed | fast | slower |
| Timing predictability | **good**: what you write is close to what the CPU runs | weaker: garbage collection, dynamic optimisation |

```
main.c, process.c ──► preprocessor ──► compiler ──► linker ──► whylate
 source        #include         object      + libraries   executable
```

## 3.2 Why C for this project

1. **Predictable timing.** No garbage collector, no interpreter, no hidden allocation, so no surprise pauses. A tool that measures microseconds must not add jitter itself.
2. **C is QNX's native language.** The tracing and timing APIs are C APIs. Another language would need adaptation layers.
3. **Direct access** to the cycle counter, the system page and thread priorities.
4. **No runtime to install on the target.** A C binary needs only the C library already there. A minimal QNX target is not guaranteed to have Python or a JVM.
5. **Industry standard** for embedded and safety-critical software.

Honest downside: C is not memory-safe. We compensate with strict warnings (`-Wall -Wextra`) and simple code.

## 3.3 Cross-compilation

The host is Windows, the target is QNX: the binary must be a **QNX** executable. A compiler producing code for a platform other than the one it runs on is a **cross-compiler**.

That is `qcc`, QNX's compiler driver. Its `-V` option picks the toolchain and target (here GCC for QNX Neutrino on x86_64; for an ARM64 board it would be a different `-V` value).

## 3.4 `make`

`make` rebuilds a file only when its sources changed. The project's Makefile has a single rule: build `whylate` from `src/main.c` and `src/process.c` (the header `process.h` is listed as a dependency, so editing it also triggers a rebuild) with `qcc`, warnings enabled, optimisation level 2. Running `make` in `target/` produces `target/whylate` (ignored by git).

## 3.5 Reading C: the few notions needed

- `#include` imports declarations from headers; `#define` creates constants.
- Fixed-size types (`pid_t`, `int`) and fixed-size buffers (`char name[256]`) keep memory use known in advance.
- A function returns `0` for success and non-zero for failure (Unix convention); `main`'s return value becomes the program's exit status, which is what lets a script decide whether a command worked.
- Pointers are memory addresses; in whylate they appear in `argv` (the command-line arguments) and in the result table passed to `process_list`.

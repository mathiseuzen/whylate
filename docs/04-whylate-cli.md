# 4. The whylate CLI and process listing

`target/src/main.c` and `target/src/process.c` / `process.h` are the only code in the project today. They form **whylate**'s first version: a command-line program that lists the running processes on the QNX target, and their threads. It is the foundation the planned analysis will build on (see [chapter 6](06-whylate-architecture.md)). The earlier jitter test, `rt_test`, has been removed from the tree. A separate test program, `rt_demo`, is built next to it (see [§5.7](05-build-and-run.md#57-test-program-rt_demo)).

> **Verification status.** `whylate list` and `whylate list --threads` have both been run on the QNX VM, as root. The `--threads` output matches `pidin`'s. The table in [§4.7](#47-verification-status) lists what is checked and what is not.

## 4.1 What a CLI is

A **CLI** (command-line interface) is a program you run from a shell by typing a command word and options, for example `whylate list`. It has no window, so it is easy to call from a script, from a build task or from `run.bat`. Its exit code tells the caller how it went.

whylate is **CLI-only**: there is no graphical interface and no daemon (background service) planned.

| Command | Status | What it does |
|---------|--------|--------------|
| `list` | implemented, run on the VM | prints one line per running process |
| `list --threads` | implemented, run on the VM | prints one line per thread: priority, policy and state |
| `list --help` | implemented | usage of the `list` command |
| `help`, `version` | implemented | usage text and version `0.1.0` |
| anything else | implemented | prints an error and the usage, exit code 2 |

Exit codes follow the Unix convention: **0** = success, **1** = runtime failure (for example `/proc` cannot be opened), **2** = usage error (unknown command or option). Processes that cannot be read do not change the exit code; they are reported on stderr (see [§4.2](#42-what-whylate-list-shows)).

## 4.2 What `whylate list` shows

Illustrative output (not from a real run):

```
    PID    PPID  THREADS  NAME
      1       0       12  /procnto
    312       1        4  /bin/devc-ser8250
    845       1        3  /bin/sh
```

- **PID**: process identifier, the number the kernel gives each process.
- **PPID**: the PID of the parent process (the process that started it).
- **THREADS**: how many threads the process currently has. A **thread** is a unit of execution inside a process.
- **NAME**: the path of the program, with a leading `/` added when the stored path lacks one, or `?` if it cannot be read.

If some processes could not be read, a line such as `whylate list: 3 process(es) not readable (Operation not permitted)` is written to **stderr**, after the table. The numbers in that message are illustrative.

## 4.3 Running as root

QNX does not let an ordinary user program open `/proc/<pid>/as` of other processes: the open fails with **"Operation not permitted"** (confirmed on the VM). So whylate must run as **root**. `run.bat` connects as root for this reason, and the [README](../README.md) asks for a root shell on the target.

Design choice: when a process cannot be read, whylate **keeps going** and counts the failures, instead of stopping. The count on stderr is what tells you the listing is incomplete.

## 4.4 How the listing is obtained

In QNX, `/proc` is a directory where each running process appears as a numbered entry. Each process also has an **address-space** file, `/proc/<pid>/as`. The program:

1. lists the numbers in `/proc` (skipping the names that are not numbers);
2. opens `/proc/<pid>/as` for each one;
3. sends it two **`devctl`** requests (`devctl` is QNX's call for sending a control command to a resource, here a process): `DCMD_PROC_INFO` for PID, parent and thread count, and `DCMD_PROC_MAPDEBUG_BASE` for the program path.

For `list --threads`, the program opens `/proc/<pid>/as` again and sends `DCMD_PROC_TIDSTATUS` in a loop. Each request asks for the first thread whose thread ID (TID) is at least a given value, and the next request starts after the TID just received. The loop ends when the kernel has no more threads.

> **To verify on the target:** the behaviour of `DCMD_PROC_TIDSTATUS` and the state values for each QNX 8.0 process type. The `list` requests are verified on the VM; the thread request is not.

### Design choices

- **Snapshot, read-only.** Each call reads the current state and exits. Nothing is changed on the target.
- **Separation of roles.** `process.c` gathers data and prints nothing; `main.c` parses the command line and prints. The same data can later feed the watcher without rewriting the reader.
- **Race tolerance.** A process can exit between the directory listing and the open. Such a process is skipped instead of causing an error.
- **Fixed-size storage.** The tables of results are fixed arrays in static memory (1024 processes, 256 threads per process). No memory is allocated dynamically, which keeps the program simple and predictable.
- **Honest fallback.** If the program path cannot be read, the name shows `?` rather than failing the whole listing.

## 4.5 `whylate list --threads`

Illustrative output (not from a real run; priorities and states are made up):

```
    PID   TID   PRIO  STATE       NAME
    312     1    10f  RECEIVE     /bin/devc-ser8250
    312     2    21f  NANOSLEEP   /bin/devc-ser8250
    845     1    10o  RUNNING     /bin/sh
```

- **TID**: thread identifier, unique inside its process.
- **PRIO**: the thread's priority. On QNX a higher number is more important (see [chapter 1](01-real-time.md#13-the-scheduler)).
- **Policy letter**, glued to the priority: `f` = FIFO, `r` = round-robin, `o` = other (the default), `s` = sporadic, `i` = interrupt service thread (the QNX policy `SCHED_HIGH_PRIORITY_IST`, seen on the VM), `?` = unknown. The first four are the POSIX scheduling policies of [§1.3](01-real-time.md#13-the-scheduler).
- **STATE**: what the thread is doing or waiting for at the moment of the snapshot. The table below gives the meaning of the names printed by the code.

| State | General meaning | Why it matters |
|-------|-----------------|----------------|
| `RUNNING` | on a CPU right now | the thread is doing work |
| `READY` | able to run, waiting for a CPU | time spent here is delay caused by the scheduler; see [§1.3](01-real-time.md#thread-states-and-why-ready-matters) |
| `RECEIVE` | waiting for a message (typical of a server waiting for requests) | normal for an idle server |
| `SEND` | sent a message, waiting for the receiver to take it | the thread depends on another process |
| `REPLY` | sent a message, waiting for the answer | the thread depends on another process |
| `MUTEX` | waiting for a mutex held by another thread | the blocking case of [§1.4](01-real-time.md#14-why-deadlines-are-missed) |
| `CONDVAR` | waiting on a condition variable | waiting for another thread to signal |
| `SEM` | waiting on a semaphore | waiting for a resource count |
| `NANOSLEEP` | sleeping until a set time | a periodic thread between two activations is normally here |
| `INTR` | waiting for an interrupt | waiting for hardware |
| `JOIN` | waiting for another thread to finish | |
| `STOPPED` | halted, for example by a signal or a debugger | not running on purpose |
| `DEAD` | the thread has ended | |

The code also names `MQ_SEND`, `MQ_RECEIVE`, `SIGSUSPEND`, `SIGWAITINFO`, `WAITPAGE`, `WAITCTX`, `RWLOCK_RD`, `RWLOCK_WR`, `BARRIER` and `PIPE`, and, added after the first VM run, `CREATE`, `DESTROY`, `MUON_MUTEX`, `TRACEBUFFER`, `INTR_ATTACH`, `TIMER_DELEG` and `SEND_NOTIFY`. The general meanings of the first group are the obvious ones (message queue, signal, page-in, context wait, read-write lock, barrier, pipe). A thread of `procnto` that showed `?` before the names were added is probably in `TRACEBUFFER` (to verify). State number 23 has no name and still prints `?`. An unknown value prints as `?`.

> **To verify:** the state names have been printed by a run on the VM, but their meanings, and the exact numbering, are not yet checked against the QNX 8.0 headers (`sys/procfs.h`) or documentation.

### Comparison with `pidin`

QNX ships **`pidin`**, a built-in utility that prints processes and threads from the same kernel data. On the VM, the output of `whylate list --threads` matches the output of `pidin`, which makes `pidin` the reference for this command. (To verify: `pidin`'s options on QNX 8.0.)

## 4.6 Limits

- At most **1024 processes** are listed. A system with more is silently truncated; the code does not warn. *Shortcut: fixed limit, raise `MAX_PROCS` or switch to dynamic allocation if the truncation matters.*
- At most **256 threads per process** are shown; extra threads are dropped silently. *Shortcut: fixed limit, raise `MAX_THREADS` if the truncation matters.*
- In `--threads` mode, the threads of a process that cannot be opened are simply not shown. The stderr count still reports it.
- The "not readable" count includes processes that exited between the directory read and the open, not only permission failures (to verify on the VM).
- The thread loop stops at the first request that fails, and that is taken as the end of the list (to verify that this never cuts a list short).
- The name is limited to 255 characters (longer paths are cut).
- It shows a single moment; it does not watch, time or judge anything. There is no PASS/FAIL yet.

## 4.7 Verification status

| Item | Status |
|------|--------|
| `whylate list` runs on the QNX VM | **verified on the VM** (yes) |
| `whylate list` as root; non-root gets "Operation not permitted" on `/proc/<pid>/as` | **verified on the VM** |
| NAME with a leading `/` | part of the `list` output, verified on the VM |
| `whylate list --threads` runs on the VM | **verified on the VM** (yes) |
| `DCMD_PROC_TIDSTATUS` loop | works on the VM; state names and numbering to verify against the QNX 8.0 headers |
| `list --threads` output compared with `pidin` | **verified on the VM**: matches |
| policy letter `i` (IST) and the added state names | seen on the VM; meanings to verify (see [§4.5](#45-whylate-list---threads)) |

The build and the run on the VM are driven by `run.bat` ([chapter 5](05-build-and-run.md)). `run.bat` runs `whylate list` only, not `--threads`.

## 4.8 Not implemented

The options shown in the [README](../README.md) (`--pid`, `--period`, `--deadline`, `--duration`) do not exist in the code. The analysis itself is planned, see [chapter 6](06-whylate-architecture.md).

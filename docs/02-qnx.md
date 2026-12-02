# 2. QNX

## 2.1 What it is

**QNX** is a commercial real-time operating system (RTOS) published by BlackBerry. It runs in cars (dashboards, driver assistance), medical devices, robots and trains. It can be **certified** for functional safety (ISO 26262, IEC 61508), which is why it appears in critical systems.

It is **POSIX**: you program it with the same API as Linux (`pthread`, `clock_nanosleep`, `printf`), plus QNX-specific calls. This project targets **QNX 8.0**; its kernel is called *Neutrino* and its development kit is the **SDP** (Software Development Platform).

## 2.2 Microkernel architecture

| | Linux (monolithic kernel) | QNX (microkernel) |
|---|---|---|
| Inside the kernel | scheduler, drivers, file systems, network stack | only scheduling, inter-process communication, interrupts, timers |
| Drivers, file systems, network | in the kernel | **ordinary user-space processes** |
| A driver crashes | may bring the whole system down | only that process dies and can be restarted |

Benefits: robustness, isolation, and a tiny kernel that is easier to keep **deterministic** (predictable response time).

## 2.3 Host and target

We do not develop *on* QNX here. We develop on **Windows (host)** and run on a **QNX VM (target)**.

```
 HOST (Windows 11)                          TARGET (QEMU VM, QNX 8.0 x86_64)
 ┌──────────────────────────┐   SSH :2222   ┌───────────────────────┐
 │ VS Code, make, qcc       │ ────────────► │ runs rt_test under    │
 │ builds the x86_64 binary │  binary sent  │ SCHED_FIFO            │
 └──────────────────────────┘               └───────────────────────┘
```

The SDP provides, on the host, the compiler (`qcc`), the target's headers and libraries, tools, and the VS Code extension. `qnxsdp-env.bat` sets the environment variables (`QNX_HOST`, `QNX_TARGET`, `PATH`).

## 2.4 QNX-specific building blocks used

| Element | Role |
|---------|------|
| `ClockCycles()` | reads the CPU cycle counter: very cheap, very precise |
| System page (`syspage`) | boot-time hardware info, notably the cycle counter frequency, needed to convert cycles to seconds |
| `clock_nanosleep` with an absolute time | POSIX sleep-until used to keep a drift-free period |
| `SCHED_FIFO` via `pthread_setschedparam` | puts a thread in the real-time class |
| `CLOCK_MONOTONIC` | clock that never goes backwards: the right one to measure durations |

## 2.5 The instrumented kernel (the key to whylate)

QNX offers an **instrumented** kernel variant that **records events**: context switches (which thread got the CPU), threads blocking and unblocking, interrupts, system calls. Every event is timestamped.

The SDP ships tools around it: a logger that records events to a file, a printer that shows them as text, and a parser library to read them from a program.

This is the data source `whylate` will use to answer *why* a deadline was missed. See [whylate architecture](06-whylate-architecture.md).

> **To verify before implementing:** the exact names of the instrumented kernel image and the trace tools in the installed SDP 8.0. This section is written from general knowledge, not checked on this machine.

## 2.6 Pitfall: measuring inside a VM

In QEMU the "machine" running QNX is a **process of the Windows host**. Windows can suspend it for several milliseconds; QNX does not notice.

Consequences:

- **Maximum** jitter measured in the VM is polluted by the host and does not represent real hardware.
- `rt_test` therefore fails only when the **average** period is off target, and counts long periods separately.
- `run.bat` does not enable hardware acceleration (`-accel whpx`): QNX does not boot with it (observed).

For valid numbers, use a real board, or at least a lightly loaded host.

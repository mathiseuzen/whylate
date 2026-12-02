# 6. whylate architecture (planned)

> **Nothing on this page is implemented.** It is the intended design, to be validated against the real QNX tracing tools (see the check in [QNX §2.5](02-qnx.md)).

## 6.1 Goal

Given a running program's PID and its timing requirements (period, deadline), detect each missed deadline and **explain the cause**, without modifying the program.

## 6.2 Pipeline

```
 instrumented kernel ──► event stream ──► per-thread timeline ──► deadline detector ──► cause analyser ──► report
   (timestamped          (context        (running / ready /      (period, jitter,      (who ran      (PASS/FAIL,
    scheduler events)     switches,       blocked intervals)      misses)               instead?)      cause, hint)
                          blocks, IRQs)
```

| Stage | Responsibility |
|-------|----------------|
| **Capture** | Record kernel events for a fixed duration, filtered to the target process where possible. |
| **Timeline** | Rebuild, for each thread, when it was running, ready-but-waiting, or blocked. |
| **Detector** | Infer each activation of the target thread, compare the measured period and completion time to the user's period and deadline, flag misses. |
| **Cause analyser** | For each miss, look at the interval where the thread was *ready but not running* or *blocked*, and identify what held it back. |
| **Report** | Human-readable text, plus an exit code for automated tests. |

## 6.3 Root causes, by priority

| Priority | Cause | How it is recognised |
|----------|-------|----------------------|
| 1 | **Preemption** by a higher-priority thread | thread was ready, another thread with a higher priority ran in that interval; name its process, thread and priority |
| 2 | **Mutex wait** | thread blocked on a mutex; identify the holder and what the holder was doing |
| later | Priority inversion, interrupts, I/O | extensions of the above |

The report quotes the culprit and a concrete hint (e.g. lower that thread's priority), as in the [README](../README.md) example.

## 6.4 Inputs the user must give

The tool **cannot guess** the period and deadline: they are requirements of the application, not properties observable from outside. Hence the `--period` and `--deadline` options.

## 6.5 Risks and open questions

- Tracing adds overhead and itself perturbs timing; its cost must be measured.
- The event volume at 1 kHz with many threads is large: buffer sizing and filtering matter.
- Inferring "an activation" from scheduler events alone is heuristic for programs that do not wait on a clear periodic timer.
- Results in a VM are not representative (see [QNX §2.6](02-qnx.md)).

## 6.6 Roadmap

1. Command-line tool and process listing (`whylate list`, [chapter 4](04-whylate-cli.md)). `list` runs on the VM as root (verified). `list --threads` (per-thread priority and state) is compiled but not yet run. The jitter baseline was removed.
2. Capture kernel events for one process.
3. Per-thread period, jitter, CPU load and missed deadlines, with PASS/FAIL.
4. Cause: preemption.
5. Cause: mutex wait.
6. Example programs: one that passes, one that fails.

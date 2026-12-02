# 1. Real-time concepts

## 1.1 What "real time" means

A **real-time** system is not a "fast" system. It is a system whose **correctness depends on when** a result arrives, not only on its value.

Example: an airbag must fire within milliseconds of an impact. A correct firing 200 ms late is a **failure**.

| Type | Consequence of being late | Example |
|------|---------------------------|---------|
| **Hard real time** | Serious failure, sometimes dangerous | airbag, ABS braking, flight control |
| **Soft real time** | Degraded quality, not catastrophic | video playback, games |

QNX mainly targets hard real time (automotive, medical, industrial, rail).

## 1.2 Core vocabulary

A **periodic** task repeats at a fixed interval.

```
time →    0         10        20        30   (ms)
          |---------|---------|---------|
          [work]     [work]     [work]
```

- **Period (T)**: time between two activations. Here: 1, 2 or 10 ms.
- **Deadline (D)**: the time limit to finish one activation's work. Finishing later is a **missed deadline**.
- **Jitter**: the gap between the *measured* period and the *intended* one. It is the central number of a jitter measurement (the first program of this project, now in git history; see §1.5).
- **Latency**: delay between an expected event (e.g. the end of a sleep) and the code actually resuming.
- **Worst case**: in real time the **average barely matters; the maximum decides**. A system that is right 99.9% of the time can still be unacceptable. That is why jitter measurements report p99 and max, not only the mean.

## 1.3 The scheduler

A CPU core runs one **thread** at a time. The operating system's **scheduler** chooses which one.

Real-time systems use **priority-based** scheduling:

- Every thread has a **priority** (higher number = more important on QNX).
- The highest-priority **ready** thread runs.
- If a higher-priority thread becomes ready, it **preempts** the running one immediately.

| POSIX policy | Behaviour |
|--------------|-----------|
| `SCHED_FIFO` | The thread keeps the CPU until it blocks, yields, or a higher-priority thread arrives. No time slicing. |
| `SCHED_RR` | Like FIFO, but threads of the *same* priority take turns. |
| `SCHED_OTHER` | Default policy, no real-time guarantee. |

The removed jitter test ran under **`SCHED_FIFO`**: only a higher-priority thread or a hardware interrupt can interrupt it. The test program `rt_demo` does the same ([chapter 5](05-build-and-run.md#57-test-program-rt_demo)).

### Thread states and why READY matters

At any instant, each thread is in a **state**: running on a CPU, ready to run, or blocked waiting for something (a message, a mutex, a timer, an interrupt). The kernel knows the state of every thread, and `whylate list --threads` prints it ([chapter 4](04-whylate-cli.md#45-whylate-list---threads)).

For deadlines, the **READY** state is the important one. A periodic thread sleeps until its next activation (state `NANOSLEEP`). When its time comes, it becomes ready, and it may then wait for a CPU because a higher-priority thread is running. Any time it spends in `READY` after its activation time is delay that its own code did not cause. A blocked state (`MUTEX`, `RECEIVE`, ...) instead tells you *what the thread waits for*.

A single snapshot shows one state at one moment, so it cannot prove that a thread was late. Seeing the READY intervals that made a deadline fail needs the timeline of kernel events, which is the planned work of [chapter 6](06-whylate-architecture.md).

## 1.4 Why deadlines are missed

This is exactly what `whylate` aims to explain.

1. **Preemption** by a higher-priority thread.
2. **Blocking on a mutex** held by a lower-priority thread.
3. **Priority inversion**: high thread H waits for a mutex held by low thread L, while medium thread M preempts L, so H is delayed by M even though M is less important. The classic fix is **priority inheritance**.
4. **Interrupts** with long handlers.
5. **Page faults**, memory allocation, blocking I/O inside the critical loop.
6. **Virtualisation**: the host pauses the whole VM (see [QNX §2.6](02-qnx.md)).

## 1.5 Measuring jitter: the principle

1. Pick a target period T.
2. Sleep until an **absolute time** (`start + k·T`), never "sleep for T". Relative sleeps add their errors up (drift); absolute ones do not.
3. At each wake-up, read a precise clock.
4. `measured period = t(k) − t(k−1)`, `jitter = |measured period − T|`.
5. Compute statistics over many samples.

The first program of this project implemented exactly this. Its source was removed from the tree and remains in git history up to commit `6a378fe`.

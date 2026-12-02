# 4. How `rt_test` works

`target/src/rt_test.c` is **step 1** of the project: a standalone program that measures how steady a 1 kHz-class periodic loop is on QNX. It is also the baseline: later, `whylate` will watch programs like this one.

## 4.1 What it does

Under `SCHED_FIFO`, it runs a periodic loop at three periods (**1, 2 and 10 ms**), takes 1000 samples of each, and prints period and jitter statistics. The exit code is 0 on success, non-zero on failure, so it can be used in a script.

Illustrative output:

```
target period  : 1000 us
samples        : 1000 (SCHED_FIFO 60)
period us      : min 990.2  avg 1000.0  max 1120.7
jitter us      : avg 4.1  p99 31.0  max 120.7
periods > 1.5x : 0
OK
```

## 4.2 The design in five ideas

**1. Real-time class first.** The thread switches itself to `SCHED_FIFO` before measuring, so ordinary processes cannot interrupt it. If this fails (e.g. insufficient privilege), the program stops with an error rather than silently measuring something else.

**2. Absolute-time sleeping.** Each iteration computes the next wake-up as a fixed multiple of the period from the start, then sleeps *until* that instant. A late wake-up in one cycle does not push the following ones later, so errors do not accumulate (no drift). This is how real periodic tasks are written.

**3. Cycle-counter timestamps.** The time of each wake-up is read from the CPU cycle counter, converted to microseconds with the frequency from the system page. It is cheaper and finer than a system call to read the clock, so the measurement disturbs the loop as little as possible.

**4. Statistics that matter in real time.** Jitter is the absolute difference between measured and target period. The program reports the mean, the **p99** (99% of cycles were at least this good) and the **max** (the worst case). It also counts periods longer than 1.5× the target as "late". Sorting the jitter values gives the percentile.

**5. A built-in sanity check.** If the *average* period is more than 10% off target, the program reports FAIL: that means the timer or the cycle-to-time conversion is broken, not that the system is jittery. It deliberately does **not** fail on the maximum, because in a VM the host alone can produce large maxima (see [QNX §2.6](02-qnx.md)).

## 4.3 Why three periods

Timer behaviour depends on the period: 1 ms is close to the limits of a software timer, while 10 ms is comfortable. Comparing the three shows whether the jitter is a constant offset (fixed overhead) or grows as the period shrinks (timer resolution limit).

## 4.4 Limits

- Measures **one thread, one priority**, with no competing load. It shows the best case; it does not stress the scheduler.
- Samples are stored in memory, so the sample count is fixed at build time.
- Results from a VM are indicative only.
- It tells you *that* the loop is jittery, never *why*. That gap is what `whylate` is for.

## 4.5 Ideas for extending it (not done)

- Add a competing higher-priority busy thread, to produce a deliberate deadline miss. This would become the "failing example" in the README's roadmap.
- Add a command-line option for period and sample count.

# whylate

A command-line tool for QNX 8.0 that tells you **why** a real-time program missed its deadline.

> **Status: idea stage.** The tool described below is not implemented yet. The name is provisional.

## What it is

A software that **analyzes the QNX kernel and watches the processes that are running**. For each watched process it checks that:

- **it stays on schedule**: its threads run at the expected period, without drifting or jittering beyond what is allowed;
- **nothing is missed**: no deadline is overrun and no expected activation is skipped.

When something goes wrong, it reports which process failed and what the kernel was doing at that moment.

## The problem

A real-time program must do its work before a deadline. When it is late, a timing measurement shows *that* it happened, but finding the cause means reading through thousands of kernel events.

## The idea

Give the tool the PID of a running program and its timing requirements. It observes the program through the QNX instrumented kernel, checks its timing against those requirements, detects missed deadlines and explains each one. The program does not need to be modified.

Planned usage (illustrative, values are made up):

```
$ whylate --pid 1234 --period 10ms --deadline 2ms --duration 30s

FAIL  thread 1: deadline missed at t=4.213 s (3.1 ms late)
Cause: preempted for 2.8 ms by "camera" (PID 5678, priority 70 > 60)
Hint:  lower the priority of "camera" below 60
```

## Planned features

| Priority | Feature |
|----------|---------|
| 1 | Capture kernel events for one process |
| 1 | Per-thread period, jitter, CPU load and missed deadlines |
| 1 | PASS/FAIL verdict, usable in automated tests |
| 1 | Root cause: preemption by a higher-priority thread |
| 2 | Root cause: waiting on a mutex |
| 2 | Example programs, one that passes and one that fails |

## Why QNX

The analysis relies on the tracing facility of the QNX instrumented kernel, which records when each thread runs, is preempted or blocks.

## Limitations

- The user must provide the period and the deadline: the tool cannot guess them.
- In a virtual machine, the host can delay the whole guest. Timing results obtained that way are not representative of real hardware.

## Documentation

Technical reference and course (real-time concepts, QNX, C, design): see [docs/](docs/index.md).

## License

[MIT](LICENSE)

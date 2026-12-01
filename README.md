# QNX Real-Time Watchdog

A software crash-test demo on **QNX 8.0**: a critical 1 kHz task must keep its timing while a secondary task crashes, gets restarted, and the CPU is saturated.

Hackathon project, work in progress.

## Concept

| Component | Role |
|-----------|------|
| **Pilot** | Critical task running at 1 kHz under `SCHED_FIFO`. It must never be late. |
| **Camera** | Lower-priority task doing non-urgent work. |
| **Watchdog** | Monitors the camera and restarts it when it crashes or stops responding. |
| **Dashboard** | Web page on the host showing the pilot's jitter live, with "Crash" and "Saturate CPU" buttons. |

## Status

- [x] 1 kHz `SCHED_FIFO` loop with period and jitter measured by `ClockCycles()`
- [ ] Live telemetry to the dashboard
- [ ] Camera task and watchdog
- [ ] Fault injection (crash, CPU load)

## Requirements

- Windows host with the QNX SDP 8.0 installed in `%USERPROFILE%\qnx800`
- A QNX 8.0 x86_64 QEMU target in `%USERPROFILE%\qnxprojects\targets\qemu-qnx800-x86_64`
- QEMU installed in `%ProgramFiles%\qemu`
- Windows OpenSSH client

## Build and run

```bat
run.bat
```

The script builds the program, boots the QNX VM if needed, copies the binary over SSH and runs it (you are asked for the `qnxuser` password).

It prints the minimum, average and maximum period, jitter statistics (average, p99, max) and the number of periods longer than 1.5 ms.

Note: under QEMU without hardware acceleration, measured jitter also depends on the host machine.

## License

[MIT](LICENSE)

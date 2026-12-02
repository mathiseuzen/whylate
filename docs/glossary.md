# Glossary

| Term | Meaning |
|------|---------|
| **Activation** | One run of a periodic task. |
| **Compiler / cross-compiler** | Translates source code to machine code; a cross-compiler produces code for another platform than the one it runs on. |
| **Context switch** | The kernel stops one thread and starts another on a CPU. |
| **Deadline** | Time limit by which an activation's work must be finished. |
| **Determinism** | Same situation, same timing: response time is predictable. |
| **Drift** | Accumulated timing error from relative sleeps. |
| **Host / target** | The machine you develop on / the machine the program runs on. |
| **Instrumented kernel** | QNX kernel variant that records timestamped events (scheduling, interrupts, calls). |
| **Jitter** | Gap between measured and intended period. |
| **Latency** | Delay between an event and the code reacting to it. |
| **Linker** | Assembles compiled objects and libraries into an executable. |
| **Microkernel** | Kernel limited to the essentials; drivers and services run as user processes. |
| **Monotonic clock** | A clock that never goes backwards. |
| **Mutex** | Lock allowing one thread at a time into a critical section. |
| **Neutrino** | Name of the QNX microkernel. |
| **p99** | The value below which 99% of samples fall. |
| **POSIX** | Standard Unix-like API (threads, timers, files). |
| **Preemption** | A higher-priority thread interrupting a lower-priority one. |
| **Priority** | A thread's importance to the scheduler. |
| **Priority inheritance** | A mutex holder temporarily takes the priority of the highest waiter, preventing priority inversion. |
| **Priority inversion** | A high-priority thread delayed by a lower-priority one via a lock. |
| **procnto** | The QNX kernel plus process manager. |
| **qcc** | QNX compiler driver. |
| **QEMU** | Emulator used to run the QNX VM on Windows. |
| **RTOS** | Real-time operating system. |
| **Scheduler** | The kernel component choosing which thread runs. |
| **SCHED_FIFO** | Fixed-priority policy without time slicing. |
| **SDP** | QNX Software Development Platform (compiler, headers, tools). |
| **System page (syspage)** | Boot-time structure with hardware information. |
| **Thread** | A unit of execution scheduled by the kernel. |
| **WCET** | Worst-case execution time. |

# Glossary

| Term | Meaning |
|------|---------|
| **Activation** | One run of a periodic task. |
| **Blocked** | A thread that waits for something (a message, a mutex, a timer, an interrupt) and cannot run until it arrives. |
| **CLI** | Command-line interface: a program driven by typed commands and options, with no window. |
| **Compiler / cross-compiler** | Translates source code to machine code; a cross-compiler produces code for another platform than the one it runs on. |
| **devctl** | QNX call that sends a control command (a request code plus data) to a resource such as a process. |
| **Exit code** | Number a program returns to its caller: 0 for success, non-zero for failure. |
| **Context switch** | The kernel stops one thread and starts another on a CPU. |
| **Deadline** | Time limit by which an activation's work must be finished. |
| **Determinism** | Same situation, same timing: response time is predictable. |
| **Drift** | Accumulated timing error from relative sleeps. |
| **Host / target** | The machine you develop on / the machine the program runs on. |
| **Interrupt service thread (IST)** | A thread that handles hardware interrupts; shown as policy `i` by `whylate list --threads`. |
| **Instrumented kernel** | QNX kernel variant that records timestamped events (scheduling, interrupts, calls). |
| **Busy spin** | Waiting by repeatedly reading the clock instead of sleeping; the CPU stays busy. Used by `rt_demo` to simulate work. |
| **CPU pinning** | Restricting a thread to a set of CPUs (a run mask); `rt_demo` pins both threads to CPU 0 so they compete. |
| **Jitter** | Gap between measured and intended period. |
| **Latency** | Delay between an event and the code reacting to it. |
| **Linker** | Assembles compiled objects and libraries into an executable. |
| **Microkernel** | Kernel limited to the essentials; drivers and services run as user processes. |
| **Monotonic clock** | A clock that never goes backwards. |
| **Mutex** | Lock allowing one thread at a time into a critical section. |
| **Neutrino** | Name of the QNX microkernel. |
| **p99** | The value below which 99% of samples fall. |
| **PID / PPID** | Process identifier / identifier of the parent process. |
| **pidin** | Built-in QNX utility that prints processes and threads; the existing equivalent of `whylate list --threads`. |
| **POSIX** | Standard Unix-like API (threads, timers, files). |
| **/proc** | Directory in which each running process appears as a numbered entry; `/proc/<pid>/as` is a process's address-space entry. |
| **Period** | Time between two activations of a periodic task. |
| **Preemption** | A higher-priority thread interrupting a lower-priority one. |
| **Release** | The instant an activation becomes due (start of its period). Response time is measured from here. |
| **Response time** | Time from an activation's release to the end of its work. A deadline miss is a response time above the deadline. |
| **Priority** | A thread's importance to the scheduler. |
| **Priority inheritance** | A mutex holder temporarily takes the priority of the highest waiter, preventing priority inversion. |
| **Priority inversion** | A high-priority thread delayed by a lower-priority one via a lock. |
| **procnto** | The QNX kernel plus process manager. |
| **qcc** | QNX compiler driver. |
| **QEMU** | Emulator used to run the QNX VM on Windows. |
| **READY** | Thread state: able to run but waiting for a CPU. Time spent here is delay caused by the scheduler. |
| **Root** | The administrator account. On QNX, whylate must run as root to read other processes' `/proc/<pid>/as`. |
| **RTOS** | Real-time operating system. |
| **Scheduler** | The kernel component choosing which thread runs. |
| **SCHED_FIFO** | Fixed-priority policy without time slicing. |
| **SDP** | QNX Software Development Platform (compiler, headers, tools). |
| **System page (syspage)** | Boot-time structure with hardware information. |
| **Thread** | A unit of execution scheduled by the kernel. |
| **Thread state** | What a thread is doing at a given moment: `RUNNING`, `READY`, or blocked (`RECEIVE`, `REPLY`, `MUTEX`, `NANOSLEEP`, ...). See [§4.5](04-whylate-cli.md#45-whylate-list---threads). |
| **TID** | Thread identifier, unique inside its process. |
| **WCET** | Worst-case execution time. |

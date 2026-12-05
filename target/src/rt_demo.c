/* rt_demo: a periodic real-time program to test whylate against.
 *   normal run : meets its deadline            -> expected PASS
 *   --stress   : a higher-priority thread hogs the CPU now and then -> expected FAIL
 * Run as root (real-time priorities need it). */
#include <pthread.h>
#include <stdint.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <time.h>
#include <unistd.h>

#define NS 1000000000LL
#define MS 1000000LL

#define MAIN_PRIO 50
#define STRESS_PRIO 60

static long long now_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * NS + t.tv_nsec;
}

static void spin_ns(long long d)
{
    long long end = now_ns() + d;
    while (now_ns() < end)
        ;
}

/* FIFO priority, and both threads on CPU 0 so the stress thread really preempts. */
static void setup_thread(int prio)
{
    struct sched_param sp = { .sched_priority = prio };
    if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp))
        fprintf(stderr, "rt_demo: cannot set FIFO priority %d (run as root)\n", prio);
    /* RUNMASK takes the mask itself as the argument, not a pointer to it */
    if (ThreadCtl(_NTO_TCTL_RUNMASK, (void *)(uintptr_t)1) == -1)
        fprintf(stderr, "rt_demo: cannot pin to CPU 0\n");
}

/* Every 50 ms, burn 4 ms of CPU at a priority above the main loop. */
static void *stress(void *arg)
{
    (void)arg;
    setup_thread(STRESS_PRIO);
    for (;;) {
        struct timespec gap = { 0, 46 * MS };
        nanosleep(&gap, NULL);
        spin_ns(4 * MS);
    }
    return NULL;
}

int main(int argc, char **argv)
{
    long period = 10, deadline = 2, work = 1, duration = 10;
    int use_stress = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--stress")) {
            use_stress = 1;
        } else if (i + 1 < argc && !strcmp(argv[i], "--period")) {
            period = atol(argv[++i]);
        } else if (i + 1 < argc && !strcmp(argv[i], "--deadline")) {
            deadline = atol(argv[++i]);
        } else if (i + 1 < argc && !strcmp(argv[i], "--work")) {
            work = atol(argv[++i]);
        } else if (i + 1 < argc && !strcmp(argv[i], "--duration")) {
            duration = atol(argv[++i]);
        } else {
            fprintf(stderr, "Usage: rt_demo [--period ms] [--deadline ms] [--work ms] [--duration s] [--stress]\n"
                            "  defaults: period 10, deadline 2, work 1, duration 10\n");
            return 2;
        }
    }
    if (period <= 0 || deadline <= 0 || work < 0 || duration <= 0) {
        fprintf(stderr, "rt_demo: values must be positive\n");
        return 2;
    }

    printf("rt_demo pid %d: period %ld ms, work %ld ms, deadline %ld ms, %ld s%s\n",
           (int)getpid(), period, work, deadline, duration, use_stress ? ", with stress" : "");
    fflush(stdout);

    setup_thread(MAIN_PRIO);
    if (use_stress) {
        pthread_t t;
        if (pthread_create(&t, NULL, stress, NULL)) {
            perror("rt_demo: pthread_create");
            return 1;
        }
    }

    long long next = now_ns(), end = next + duration * NS, worst = 0;
    long cycles = 0, misses = 0;
    long long late_sum = 0, late_max = 0;
    do {
        next += period * MS;
        struct timespec at = { next / NS, next % NS };
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &at, NULL);
        long long late = now_ns() - next; /* release -> actual wake-up */
        late_sum += late;
        if (late > late_max)
            late_max = late;
        spin_ns(work * MS);
        long long response = now_ns() - next; /* release -> end of work */
        cycles++;
        if (response > worst)
            worst = response;
        if (response > deadline * MS)
            misses++;
    } while (next < end);

    printf("wake-up lateness: mean %.3f ms, max %.3f ms\n", late_sum / 1e6 / cycles, late_max / 1e6);
    printf("%ld cycles, worst response %.3f ms, %ld deadline misses -> %s\n",
           cycles, worst / 1e6, misses, misses ? "FAIL" : "PASS");
    return misses ? 1 : 0;
}

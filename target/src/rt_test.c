/* Step 1: 1 kHz SCHED_FIFO loop, period measured with ClockCycles(). */
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>

#define PERIOD_NS 1000000L
#define SAMPLES   5000
#define PRIORITY  60

static int cmp_double(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int main(void)
{
    static double jitter_us[SAMPLES]; /* |measured period - 1000 us| */
    struct sched_param sp = { .sched_priority = PRIORITY };
    int rc = pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp);
    if (rc != 0) {
        fprintf(stderr, "pthread_setschedparam: %s\n", strerror(rc));
        return 1;
    }

    const double cps = (double)SYSPAGE_ENTRY(qtime)->cycles_per_sec;
    double sum = 0, min_p = 1e12, max_p = 0, total = 0;
    int late = 0;
    struct timespec next;
    if (clock_gettime(CLOCK_MONOTONIC, &next) != 0) {
        perror("clock_gettime");
        return 1;
    }

    uint64_t prev = 0;
    for (int i = -1; i < SAMPLES; i++) { /* i == -1 only primes prev */
        next.tv_nsec += PERIOD_NS;
        if (next.tv_nsec >= 1000000000L) {
            next.tv_nsec -= 1000000000L;
            next.tv_sec++;
        }
        /* absolute deadline: wake-up errors do not accumulate */
        rc = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);
        if (rc != 0) {
            fprintf(stderr, "clock_nanosleep: %s\n", strerror(rc));
            return 1;
        }
        uint64_t now = ClockCycles();
        if (i >= 0) {
            double period = (double)(now - prev) * 1e6 / cps;
            double j = period > 1000 ? period - 1000 : 1000 - period;
            jitter_us[i] = j;
            sum += j;
            total += period;
            if (period < min_p) min_p = period;
            if (period > max_p) max_p = period;
            if (period > 1500) late++;
        }
        prev = now;
    }

    qsort(jitter_us, SAMPLES, sizeof jitter_us[0], cmp_double);
    printf("cycles_per_sec : %.0f\n", cps);
    printf("samples        : %d (SCHED_FIFO %d)\n", SAMPLES, PRIORITY);
    printf("period us      : min %.1f  avg %.1f  max %.1f\n", min_p, total / SAMPLES, max_p);
    printf("jitter us      : avg %.1f  p99 %.1f  max %.1f\n",
           sum / SAMPLES, jitter_us[SAMPLES * 99 / 100], jitter_us[SAMPLES - 1]);
    printf("periods > 1.5ms: %d\n", late);

    /* self-check: a mean far from 1 ms means the timer or the cycle math is wrong */
    double avg = total / SAMPLES;
    if (avg < 900 || avg > 1100) {
        puts("FAIL: average period is not ~1000 us");
        return 1;
    }
    puts("OK");
    return 0;
}

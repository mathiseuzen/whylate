#ifndef WHYLATE_PROCESS_H
#define WHYLATE_PROCESS_H

#include <sys/types.h>

typedef struct {
    pid_t pid;
    pid_t parent;
    int   threads;
    char  name[256];
} proc_entry;

/* Fills out[] with up to max running processes. Returns how many, or -1 on error.
 * skipped = processes that could not be read; why = last reason (or NULL). */
int process_list(proc_entry *out, int max, int *skipped, const char **why);


typedef struct {
    int tid;
    int priority;
    char policy;        /* 'f' FIFO, 'r' round-robin, 'o' other, 's' sporadic, 'i' interrupt thread, '?' */
    const char *state;  /* "RUNNING", "READY", "RECEIVE", ... */
} thread_entry;

/* Fills out[] with up to max threads of process pid. Returns how many, or -1 on error. */
int thread_list(pid_t pid, thread_entry *out, int max);

#endif

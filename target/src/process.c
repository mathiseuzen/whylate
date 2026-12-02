#include "process.h"

#include <ctype.h>
#include <devctl.h>
#include <errno.h>
#include <dirent.h>
#include <fcntl.h>
#include <limits.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/procfs.h>
#include <unistd.h>

/* Reads one process through /proc/<pid>/as. Returns 0, or an errno value. */
static int read_process(pid_t pid, proc_entry *e)
{
    char path[64];
    snprintf(path, sizeof path, "/proc/%d/as", (int)pid);
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return errno;

    procfs_info info;
    int rc = devctl(fd, DCMD_PROC_INFO, &info, sizeof info, NULL);
    if (rc != EOK) {
        close(fd);
        return rc;
    }
    e->pid = info.pid;
    e->parent = info.parent;
    e->threads = info.num_threads;

    struct {
        procfs_debuginfo info;
        char buf[PATH_MAX];
    } dbg;
    if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &dbg, sizeof dbg, NULL) == EOK)
        snprintf(e->name, sizeof e->name, "%s%s", dbg.info.path[0] == '/' ? "" : "/", dbg.info.path);
    else
        snprintf(e->name, sizeof e->name, "?");
    close(fd);
    return 0;
}

int process_list(proc_entry *out, int max, int *skipped, const char **why)
{
    DIR *d = opendir("/proc");
    if (!d)
        return -1;

    int n = 0, bad = 0;
    const char *last = NULL;
    struct dirent *de;
    while (n < max && (de = readdir(d)) != NULL) {
        if (!isdigit((unsigned char)de->d_name[0]))
            continue;
        /* A process can exit between readdir and open: skip it. */
        int err = read_process((pid_t)atoi(de->d_name), &out[n]);
        if (err == 0)
            n++;
        else {
            bad++;
            last = strerror(err);
        }
    }
    closedir(d);
    if (skipped)
        *skipped = bad;
    if (why)
        *why = last;
    return n;
}

static const char *state_name(unsigned s)
{
    static const char *const names[] = {
        "DEAD", "RUNNING", "READY", "STOPPED", "SEND", "RECEIVE", "REPLY",
        "MQ_SEND", "MQ_RECEIVE", "WAITPAGE", "SIGSUSPEND", "SIGWAITINFO",
        "NANOSLEEP", "MUTEX", "CONDVAR", "JOIN", "INTR", "SEM", "WAITCTX",
        "RWLOCK_RD", "RWLOCK_WR", "BARRIER", "PIPE", "?", "CREATE", "DESTROY",
        "MUON_MUTEX", "TRACEBUFFER", "INTR_ATTACH", "TIMER_DELEG", "SEND_NOTIFY"
    };
    return s < sizeof names / sizeof *names ? names[s] : "?";
}

static char policy_letter(unsigned p)
{
    switch (p) {
    case SCHED_FIFO:     return 'f';
    case SCHED_RR:       return 'r';
    case SCHED_OTHER:    return 'o';
    case SCHED_SPORADIC: return 's';
    case SCHED_HIGH_PRIORITY_IST: return 'i'; /* interrupt service thread */
    default:             return '?';
    }
}

int thread_list(pid_t pid, thread_entry *out, int max)
{
    char path[64];
    snprintf(path, sizeof path, "/proc/%d/as", (int)pid);
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return -1;

    int n = 0;
    procfs_status st;
    /* TIDSTATUS returns the first thread whose tid is >= st.tid; ask for the next one each time. */
    for (int tid = 1; n < max; tid = st.tid + 1) {
        st.tid = tid;
        if (devctl(fd, DCMD_PROC_TIDSTATUS, &st, sizeof st, NULL) != EOK)
            break;
        out[n].tid = st.tid;
        out[n].priority = st.priority;
        out[n].policy = policy_letter(st.policy);
        out[n].state = state_name(st.state);
        n++;
    }
    close(fd);
    return n;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "process.h"

#define VERSION "0.1.0"
#define MAX_PROCS 1024
#define MAX_THREADS 256

static void usage(FILE *f)
{
    fputs("whylate " VERSION " - watch QNX processes and explain missed deadlines\n"
          "\n"
          "Usage: whylate <command> [options]\n"
          "\n"
          "Commands:\n"
          "  list        list the running processes\n"
          "  help        show this help\n"
          "  version     show the version\n"
          "\n"
          "Run 'whylate <command> --help' for details on a command.\n",
          f);
}

static void print_processes(const proc_entry *procs, int n)
{
    printf("%7s %7s %7s  %s\n", "PID", "PPID", "THREADS", "NAME");
    for (int i = 0; i < n; i++)
        printf("%7d %7d %7d  %s\n", (int)procs[i].pid, (int)procs[i].parent,
               procs[i].threads, procs[i].name);
}

static void print_threads(const proc_entry *procs, int n)
{
    static thread_entry th[MAX_THREADS];

    printf("%7s %4s %5s  %-11s %s\n", "PID", "TID", "PRIO", "STATE", "NAME");
    for (int i = 0; i < n; i++) {
        int t = thread_list(procs[i].pid, th, MAX_THREADS);
        for (int j = 0; j < t; j++)
            printf("%7d %4d %4d%c  %-11s %s\n", (int)procs[i].pid, th[j].tid,
                   th[j].priority, th[j].policy, th[j].state, procs[i].name);
    }
}

static int cmd_list(int argc, char **argv)
{
    int threads = 0;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
            puts("Usage: whylate list [--threads]\n"
                 "\n"
                 "Prints PID, parent PID, thread count and name of every process.\n"
                 "--threads  print one line per thread instead: priority, policy\n"
                 "           (f=FIFO, r=round-robin, o=other, s=sporadic) and state.");
            return 0;
        }
        if (!strcmp(argv[i], "--threads")) {
            threads = 1;
            continue;
        }
        fprintf(stderr, "whylate list: unknown option '%s'\n", argv[i]);
        return 2;
    }

    static proc_entry procs[MAX_PROCS];
    int skipped = 0;
    const char *why = NULL;
    int n = process_list(procs, MAX_PROCS, &skipped, &why);
    if (n < 0) {
        perror("whylate list: cannot read /proc");
        return 1;
    }

    if (threads)
        print_threads(procs, n);
    else
        print_processes(procs, n);

    if (skipped)
        fprintf(stderr, "whylate list: %d process(es) not readable (%s)\n", skipped, why);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        usage(stderr);
        return 2;
    }
    const char *cmd = argv[1];

    if (!strcmp(cmd, "list"))
        return cmd_list(argc - 1, argv + 1);
    if (!strcmp(cmd, "help") || !strcmp(cmd, "--help") || !strcmp(cmd, "-h")) {
        usage(stdout);
        return 0;
    }
    if (!strcmp(cmd, "version") || !strcmp(cmd, "--version")) {
        puts("whylate " VERSION);
        return 0;
    }

    fprintf(stderr, "whylate: unknown command '%s'\n\n", cmd);
    usage(stderr);
    return 2;
}

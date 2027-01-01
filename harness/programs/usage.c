// Diagnostic wrapper for wall time, child resource use and inherited user counters.
//
// This is not part of the harness because on Linux, a program starts with the peak memory of the one that launched it. So that
// one has to be smaller than anything that is measured.
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static int64_t now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000000LL + t.tv_nsec;
}

#ifdef __linux__
#include <linux/perf_event.h>
#include <sys/syscall.h>
#include <sys/ioctl.h>

static const int PEAK_UNIT = 1024;

// Counts what this process does from now on, and all that it starts. Needs `sysctl kernel.perf_event_paranoid` at 2 or less.
static int count(uint64_t event, int leader) {
    struct perf_event_attr what = {.type = PERF_TYPE_HARDWARE, .size = sizeof what, .config = event};
    what.disabled = leader == -1;
    what.inherit = what.exclude_kernel = what.exclude_hv = 1;
    what.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING;
    return syscall(SYS_perf_event_open, &what, 0, -1, leader, PERF_FLAG_FD_CLOEXEC);
}
#else
static const int PEAK_UNIT = 1;
#endif

struct counter { uint64_t value, enabled, running; };

static struct counter sample(int fd) {
    struct counter c = {0};
    if (fd < 0 || read(fd, &c, sizeof c) != sizeof c) return (struct counter){0};
    return c;
}

static long long micros(struct timeval t) {
    return t.tv_sec * 1000000LL + t.tv_usec;
}

int main(int words, char **word) {
    if (words < 3) return 2;
    int leader = -1, clocks = -1, status;
#ifdef __linux__
    leader = count(PERF_COUNT_HW_INSTRUCTIONS, -1);
    if (leader >= 0) {
        clocks = count(PERF_COUNT_HW_CPU_CYCLES, leader);
        if (ioctl(leader, PERF_EVENT_IOC_ENABLE, PERF_IOC_FLAG_GROUP) != 0) return 1;
    }
#endif
    int64_t start = now();
    pid_t child = vfork();
    if (child == 0) {
        // Its messages are dropped.
        int nowhere = open("/dev/null", O_WRONLY);
        dup2(nowhere, 2);
        close(nowhere);
        execvp(word[2], word + 2);
        _exit(127);
    }
    struct rusage used;
    if (child < 0 || wait4(child, &status, 0, &used) != child) return 1;
    int64_t end = now();
#ifdef __linux__
    if (leader >= 0 && ioctl(leader, PERF_EVENT_IOC_DISABLE, PERF_IOC_FLAG_GROUP) != 0) return 1;
#endif
    struct counter ins = sample(leader), cycles = sample(clocks);
    FILE *result = fopen(word[1], "w");
    if (!result) return 1;
    fprintf(result, "%lld %lld %llu %llu %llu %llu %llu %llu %lld %lld %ld %ld %ld %ld\n",
            (long long)(end - start), (long long)used.ru_maxrss * PEAK_UNIT,
            (unsigned long long)ins.value, (unsigned long long)cycles.value,
            (unsigned long long)ins.enabled, (unsigned long long)ins.running,
            (unsigned long long)cycles.enabled, (unsigned long long)cycles.running,
            micros(used.ru_utime), micros(used.ru_stime), used.ru_minflt, used.ru_majflt,
            used.ru_nvcsw, used.ru_nivcsw);
    if (fclose(result)) return 1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}

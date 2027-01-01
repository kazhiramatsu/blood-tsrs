// Untimed phase-breakdown helper returning monotonic time and RUSAGE_SELF counters.
#include <stddef.h>
#include <stdint.h>
#include <sys/resource.h>
#include <time.h>

void tsrs_rusage_snap(int64_t *out, size_t len) {
    if (!out || len < 5) return;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    struct rusage u;
    if (getrusage(RUSAGE_SELF, &u) != 0) {
        for (size_t i = 0; i < 5; i++) out[i] = 0;
        return;
    }
    out[0] = (int64_t)ts.tv_sec * 1000000000LL + (int64_t)ts.tv_nsec;
    out[1] = (int64_t)u.ru_utime.tv_sec * 1000000LL + (int64_t)u.ru_utime.tv_usec;
    out[2] = (int64_t)u.ru_stime.tv_sec * 1000000LL + (int64_t)u.ru_stime.tv_usec;
    out[3] = (int64_t)u.ru_minflt;
    out[4] = (int64_t)u.ru_maxrss;
}

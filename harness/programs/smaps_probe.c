// Untimed diagnostic helper loaded via LD_PRELOAD to capture /proc/self/smaps_rollup
// and getrusage(RUSAGE_SELF) right before process exit on unmodified binaries.
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>

__attribute__((destructor))
static void tsrs_dump_smaps(void) {
    const char *path = getenv("TSRS_SMAPS_OUT");
    if (!path || !path[0]) return;
    struct rusage u;
    if (getrusage(RUSAGE_SELF, &u) != 0) return;
    FILE *out = fopen(path, "w");
    if (!out) return;
    long long utime_us = (long long)u.ru_utime.tv_sec * 1000000LL + (long long)u.ru_utime.tv_usec;
    long long stime_us = (long long)u.ru_stime.tv_sec * 1000000LL + (long long)u.ru_stime.tv_usec;
    fprintf(out, "utime_us %lld\nstime_us %lld\nminflt %ld\nmajflt %ld\nmaxrss_kb %ld\n",
            utime_us, stime_us, u.ru_minflt, u.ru_majflt, u.ru_maxrss);
    FILE *in = fopen("/proc/self/smaps_rollup", "r");
    if (in) {
        char buf[512];
        while (fgets(buf, sizeof buf, in)) {
            fputs(buf, out);
        }
        fclose(in);
    }
    fclose(out);
}

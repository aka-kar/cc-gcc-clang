#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/resource.h>
#include <sys/utsname.h>

#ifndef COMPILER_NAME
#define COMPILER_NAME "unknown"
#endif

double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

double peak_rss_mb(void) {
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
#if defined(__linux__)
    return ru.ru_maxrss / 1024.0;
#else
    return ru.ru_maxrss / (1024.0 * 1024.0);
#endif
}

void cpu_test(void) {
    volatile long count = 0;
    for (long n = 2; n < 200000; n++) {
        int prime = 1;
        for (long i = 2; i * i <= n; i++) {
            if (n % i == 0) { prime = 0; break; }
        }
        count += prime;
    }
}

void memory_test(void) {
    size_t n = 100000000; /* ~400MB */
    int *a = malloc(n * sizeof(int));
    if (!a) return;
    for (size_t i = 0; i < n; i++) a[i] = i;
    volatile long sum = 0;
    for (size_t i = 0; i < n; i++) sum += a[i];
    free(a);
}

void syscall_test(void) {
    for (int i = 0; i < 10000000; i++)
        getpid();
}

void platform(char *buf, size_t sz) {
    struct utsname u;
    uname(&u);
    snprintf(buf, sz, "%s-%s", u.sysname, u.machine);
}

int main(void) {
    FILE *f = fopen("runtime_results.csv", "a");
    if (!f) return 1;

    char plat[64];
    platform(plat, sizeof(plat));

    double t0;

    t0 = now_sec();
    cpu_test();
    fprintf(f, "cpu,%s,%s,%.6f,%.2f\n",
            plat, COMPILER_NAME, now_sec() - t0, peak_rss_mb());
    fflush(f);
    sleep(10);

    t0 = now_sec();
    memory_test();
    fprintf(f, "memory,%s,%s,%.6f,%.2f\n",
            plat, COMPILER_NAME, now_sec() - t0, peak_rss_mb());
    fflush(f);
    sleep(10);

    t0 = now_sec();
    syscall_test();
    fprintf(f, "syscall,%s,%s,%.6f,%.2f\n",
            plat, COMPILER_NAME, now_sec() - t0, peak_rss_mb());

    fclose(f);
    return 0;
}

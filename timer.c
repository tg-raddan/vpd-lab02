#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "timer.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

static long long hr_now(void)
{
    LARGE_INTEGER value;
    QueryPerformanceCounter(&value);
    return (long long)value.QuadPart;
}

static long long hr_frequency(void)
{
    LARGE_INTEGER value;
    QueryPerformanceFrequency(&value);
    return (long long)value.QuadPart;
}
#else
static long long hr_now(void)
{
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return (long long)ts.tv_sec * 1000000000LL + (long long)ts.tv_nsec;
    }
    perror("clock_gettime");
    exit(EXIT_FAILURE);
}

static long long hr_frequency(void)
{
    return 1000000000LL;
}
#endif

void timer_start(Timer *t)
{
    if (t == NULL) {
        return;
    }
    t->wall_start = time(NULL);
    t->cpu_start = clock();
    t->hr_freq = hr_frequency();
    t->hr_start = hr_now();
    t->wall_end = t->wall_start;
    t->cpu_end = t->cpu_start;
    t->hr_end = t->hr_start;
}

void timer_stop(Timer *t)
{
    if (t == NULL) {
        return;
    }
    t->wall_end = time(NULL);
    t->cpu_end = clock();
    t->hr_end = hr_now();
}

double timer_wall_seconds(const Timer *t)
{
    if (t == NULL) {
        return 0.0;
    }
    return difftime(t->wall_end, t->wall_start);
}

double timer_cpu_seconds(const Timer *t)
{
    if (t == NULL) {
        return 0.0;
    }
    return (double)(t->cpu_end - t->cpu_start) / (double)CLOCKS_PER_SEC;
}

double timer_hr_seconds(const Timer *t)
{
    if (t == NULL || t->hr_freq <= 0) {
        return 0.0;
    }
    return (double)(t->hr_end - t->hr_start) / (double)t->hr_freq;
}

double timer_elapsed_seconds(const Timer *t)
{
    long long now;
    if (t == NULL || t->hr_freq <= 0) {
        return 0.0;
    }
    now = hr_now();
    return (double)(now - t->hr_start) / (double)t->hr_freq;
}

#ifndef TIMER_H
#define TIMER_H

#include <time.h>

typedef struct Timer {
    time_t wall_start;
    time_t wall_end;
    clock_t cpu_start;
    clock_t cpu_end;
    long long hr_start;
    long long hr_end;
    long long hr_freq;
} Timer;

void timer_start(Timer *t);
void timer_stop(Timer *t);
double timer_wall_seconds(const Timer *t);
double timer_cpu_seconds(const Timer *t);
double timer_hr_seconds(const Timer *t);
double timer_elapsed_seconds(const Timer *t);

#endif

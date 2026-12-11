#ifndef TIMER_H
#define TIMER_H
#include <time.h>

static inline double get_time_sec(clock_t start, clock_t end) {
    return (double)(end - start) / CLOCKS_PER_SEC;
}

#endif

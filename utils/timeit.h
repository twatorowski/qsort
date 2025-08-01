/**
 * @file timeit.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-07-19
 *
 * @copyright Copyright (c) 2025
**/

#ifndef UTILS_TIMEIT_H
#define UTILS_TIMEIT_H

#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <sys/time.h>


#include "utils/log.h"
#include "utils/utils.h"

/* timestamp */
typedef uint64_t timeus_t;

/**
 * @brief get the time difference between current time and 'last'
 * timestamp in microseconds. If 'last' is 0 then current timestamp will be
 * returned.
 *
 * If last is not zero then you gan still get the current time by using '*curr'
 * parameter.
 *
 * @param last last value of the timestamp or 0 if last is given then
 * differential will be returned
 * @param curr optional placeholder for current timestamp
 *
 * @return uint64_t diff between current time and 'last' timestamp
**/
static inline timeus_t timeus(timeus_t last, timeus_t *curr)
{
    /* time */
    struct timeval tv; gettimeofday(&tv, 0);
    /* combine the fields to get the timestamp in us */
    timeus_t _curr = (timeus_t)tv.tv_sec * 1000000 + (timeus_t)tv.tv_usec;
    /* store as per callers request */
    if (curr) *curr = _curr;

    /* return the time differential */
    return _curr - last;
}

/* profiling section descriptor */
typedef struct timeit {
    /* timestamp */
    timeus_t ts;
    /* profiling message */
    const char *label;
    /* number of iterations */
    int n, n_done;
} timeit_t;


/* prefix to the profiling message */
#define TIMEIT_MSG_PRFX                                                      \
    "[" "\033[92;1;4m""PROFILE""\033[0m " __FILE__ ":" __LINE_STRING__ "] "

/* assign a cleanup function to be called at the scope exit */
#define CLEANUP(f)              __attribute__ ((cleanup (f)))

/* use the for loop as a wrapper for profiling a section of a code */
#define timeit(label, iterations)                                     \
    for (timeit_t __p CLEANUP(__timeit_cleanup) =                    \
        { timeus(0, 0), (TIMEIT_MSG_PRFX label), iterations, 0 }; \
        __p.n_done < __p.n; __p.n_done++)

/* finalizer function to the with_profiling block */
static inline void __timeit_cleanup(timeit_t *ti)
{
    /* all of this is for logging purposes */
    #if LOG <= LOG_INFO
        /* get the time difference since we started */
        timeus_t dt = timeus(ti->ts, 0);
        timeus_t us = dt % 1000, ms = dt / 1000;
        /* placeholder for the string that will show time per iteration */
        char per_iter_str[64] = "";

        /* more than one iteration? */
        if (ti->n_done > 1) {
            /* recompute values to represent time per iteration */
            uint64_t dti = dt / ti->n_done, usi = dti % 1000, msi = dti / 1000;
            /* prepare the string */
            snprintf(per_iter_str, sizeof(per_iter_str),
                "(%lu.%03lu ms/iter)", msi, usi);
        }

        /* print the message */
        log_i("%s: %d iterations took %lu.%03lu ms %s", ti->label,
            ti->n_done, ms, us, per_iter_str);
    #else
        (void)ti;
    #endif
}

#endif /* UTILS_TIMEIT_H */

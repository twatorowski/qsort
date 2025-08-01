/**
 * @file qsort.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-07-22
 *
 * @copyright Copyright (c) 2025
**/

#ifndef QSORT_QSORT_H
#define QSORT_QSORT_H

#include "utils/utils.h"


/* generate shell sorting function */
#define QSORT_GENERATE_SSORT(func_name, data_type, comp_func_or_macro)         \
/* for small data sets it may be more efficient to use this algorithm instead  \
 * of quicksort as it does less 'swaps' (for a large data record swap is       \
 * expensive) */                                                               \
void func_name(data_type *arr, int lo, int hi, void *ctx)                      \
{                                                                              \
    /* Marcin Ciura's magic numbers */                                         \
    static const int gaps[] = {701, 301, 132, 57, 23, 10, 4, 1};               \
    static const int gap_cnt = elems(gaps);                                    \
                                                                               \
    /* nothing to do */                                                        \
    if (lo < 0 || lo >= hi)                                                    \
        return;                                                                \
                                                                               \
    /* initialize the counter limit and move the array pointer to where the    \
     * sorting should start */                                                 \
    int n = hi - lo + 1; arr += lo;                                            \
                                                                               \
    /* for every gap */                                                        \
    for (int g = 0; g < gap_cnt; g++) {                                        \
        /* get the gap size */                                                 \
        int gap = gaps[g];                                                     \
        /* for every 'front' element */                                        \
        for (int i = gap, j; i < n; i++) {                                     \
            /* store the front array element */                                \
            data_type temp = arr[i];                                           \
            /* scan elements to the 'back' and move them to the front */       \
            for (j = i; j >= gap; j -= gap) {                                  \
                /* if (arr[j - gap] < temp) */                                 \
                if (comp_func_or_macro(&arr[j - gap], &temp, ctx) <= 0)        \
                    break;                                                     \
                arr[j] = arr[j - gap];                                         \
            }                                                                  \
            /* put the front element into the right place */                   \
            arr[j] = temp;                                                     \
        }                                                                      \
    }                                                                          \
}


/* generate a single-threaded quick sort function fine tuned for given
 * data type */
#define QSORT_GENERATE_QSORT(func_name, data_type, comp_func_or_macro,         \
    shell_threshold)                                                           \
/* start with generating the shell sorter for this data type*/                 \
static QSORT_GENERATE_SSORT(func_name##_Shell, data_type, comp_func_or_macro); \
/* and finally generate the sorting function */                                \
void func_name(data_type *arr, int lo, int hi, void *ctx)                      \
{                                                                              \
    /* nothing to sort */                                                      \
    if (lo < 0 || lo >= hi)                                                    \
        return;                                                                \
                                                                               \
    /* in case of small data sets it's more efficient to use Shell's           \
     * sorting algorithm */                                                    \
    if (hi - lo <= shell_threshold) {                                          \
        func_name##_Shell(arr, lo, hi, ctx); return;                           \
    }                                                                          \
                                                                               \
    /* initialize pivot to be in the middle of the array. we need to           \
     * hold the copy, not just the pointer beause the contents of              \
     * the element indexed by (lo+hi) / 2  may change due to one of            \
     * the swaps from below */                                                 \
    data_type pivot = arr[(lo + hi) / 2];                                      \
    /* lesser, equal and greater indices */                                    \
    int lt = lo, eq = lo, gt = hi;                                             \
                                                                               \
    /* Iterate and compare all elements with the pivot*/                       \
    while (eq <= gt) {                                                         \
        /* compare the element with pivot */                                   \
        int comp = comp_func_or_macro(&arr[eq], &pivot, ctx);                  \
        /* arr[eq] < pivot */                                                  \
        if (comp < 0) {                                                        \
            if (eq != lt) swap(arr[eq], arr[lt]); lt++; eq++;                  \
        /* arr[eq] > pivot */                                                  \
        } else if (comp > 0) {                                                 \
            swap(arr[eq], arr[gt]); gt--;                                      \
        /* arr[eq] = pivot */                                                  \
        } else {                                                               \
            eq++;                                                              \
        }                                                                      \
    }                                                                          \
    /* divice et impera */                                                     \
    func_name(arr, lo, lt - 1, ctx);                                           \
    func_name(arr, gt + 1, hi, ctx);                                           \
}



/* generate search sorted function for any given data type */
#define QSORT_GENERATE_SEARCH(func_name, data_type, val_data_type,             \
    comp_func_or_macro)                                                        \
int func_name(data_type *arr, int lo, int hi, val_data_type val,               \
    void *context, int *result)                                                \
{                                                                              \
    int a = lo, b = hi+1, m, c = -2;                                           \
    /* loop until we found the closest element */                              \
    while (a + 1 != b) {                                                       \
        /* get the middle element index */                                     \
        m = (a + b) / 2;                                                       \
        c = comp_func_or_macro(arr + m, &val, context);                        \
        /* value is less than midpoint element */                              \
        if (c > 0) {                                                           \
            b = m;                                                             \
        /* value is greater than midpoint element */                           \
        } else if (c < 0) {                                                    \
            a = m;                                                             \
        /* value is found */                                                   \
        } else {                                                               \
            a = m; break;                                                      \
        }                                                                      \
    }                                                                          \
    /* caller wants us to set the search result value? */                      \
    if (result) {                                                              \
        /* not a single comparison took place? */                              \
        if (c == -2)                                                           \
            c = comp_func_or_macro(arr + a, &val, context);                    \
        *result = c;                                                           \
    }                                                                          \
    /* return the index */                                                     \
    return a;                                                                  \
}


/* are we allowed to use multithreading? */
#ifdef MULTITHREADING

/* generate worker that is compatible with what pthread expects us to
 * implement */
#define QSORT_GENERATE_WORKER(worker_name, sorter_name, data_type)             \
/* pthread worker */                                                           \
void * worker_name(void *_arg)                                                 \
{                                                                              \
    /* start with declaration */                                               \
    void sorter_name(data_type *arr, int lo, int hi, void *ctx);               \
    /* unpack the argument to the worker */                                    \
    struct { data_type *arr; int lo, hi; void *ctx; } *arg = _arg;             \
    /* call the sorting routine */                                             \
    sorter_name(arg->arr, arg->lo, arg->hi, arg->ctx);                         \
    /* pthread expects us to return something but we don't have anything       \
     * sinteresting to return as we do the sorting in-situ */                  \
    return 0;                                                                  \
}                                                                              \

/* generate a multithreaded quick sort function fine tuned for given
 * data type */
#define QSORT_GENERATE_QSORTMT(func_name, data_type, comp_func_or_macro,       \
    shell_threshold, thread_threshold)                                         \
/* start with generating the shell sorter for this data type*/                 \
static QSORT_GENERATE_SSORT(func_name##_Shell, data_type, comp_func_or_macro); \
/* generate the worker function */                                             \
static QSORT_GENERATE_WORKER(func_name##_Worker, func_name, data_type);        \
/* and finally generate the sorting function */                                \
void func_name(data_type *arr, int lo, int hi, void *ctx)                      \
{                                                                              \
    /* nothing to sort */                                                      \
    if (lo < 0 || lo >= hi)                                                    \
        return;                                                                \
                                                                               \
    /* in case of small data sets it's more efficient to use Shell's           \
     * sorting algorithm */                                                    \
    if (hi - lo <= shell_threshold) {                                          \
        func_name##_Shell(arr, lo, hi, ctx); return;                           \
    }                                                                          \
                                                                               \
    /* initialize pivot to be in the middle of the array. we need to           \
     * hold the copy, not just the pointer beause the contents of              \
     * the element indexed by (lo+hi) / 2  may change due to one of            \
     * the swaps from below */                                                 \
    data_type pivot = arr[(lo + hi) / 2];                                      \
    /* lesser, equal and greater indices */                                    \
    int lt = lo, eq = lo, gt = hi;                                             \
                                                                               \
    /* Iterate and compare all elements with the pivot*/                       \
    while (eq <= gt) {                                                         \
        /* compare the element with pivot */                                   \
        int comp = comp_func_or_macro(&arr[eq], &pivot, ctx);                  \
        /* arr[eq] < pivot */                                                  \
        if (comp < 0) {                                                        \
            swap(arr[eq], arr[lt]); lt++; eq++;                                \
        /* arr[eq] > pivot */                                                  \
        } else if (comp > 0) {                                                 \
            swap(arr[eq], arr[gt]); gt--;                                      \
        /* arr[eq] = pivot */                                                  \
        } else {                                                               \
            eq++;                                                              \
        }                                                                      \
    }                                                                          \
    /* thread ids */                                                           \
    pthread_t th_lo = 0, th_hi = 0;                                            \
    /* prepare arguments for the worker functions */                           \
    struct { data_type *arr; int lo, hi; void *ctx; }                          \
        a = { arr, lo, lt - 1, ctx }, b = { arr, gt + 1, hi, ctx };            \
                                                                               \
    /* start sorting the lower part */                                         \
    if (lt - 1 - lo <= thread_threshold ||                                     \
        tpool_create(&th_lo, 0, func_name##_Worker, &a, 0) != 0)               \
            func_name(arr, lo, lt - 1, ctx);                                   \
                                                                               \
    /* start sorting the higher part */                                        \
    if (hi - gt + 1 <= thread_threshold ||                                     \
        tpool_create(&th_hi, 0, func_name##_Worker, &b, 0) != 0)               \
            func_name(arr, gt + 1, hi, ctx);                                   \
                                                                               \
    /* if threads were created then join them */                               \
    if (th_lo != 0) tpool_join(th_lo, 0);                                      \
    if (th_hi != 0) tpool_join(th_hi, 0);                                      \
}
#endif


#endif /* QSORT_QSORT_H */

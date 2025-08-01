#include <string.h>
#include <stdlib.h>

#include "utils/tpool.h"
#include "utils/error.h"

#define LOG LOG_DEBUG
#include "utils/log.h"
#include "utils/timeit.h"

#define MULTITHREADING
#include "qsort/qsort.h"

/* do the comparison between two data elements */
static int comp_floats(float *a, float *b, void *ctx)
{
    /* unused */
    (void) ctx;

    if (*a < *b) return -1;
    if (*a > *b) return +1;
    return 0;
}

/* generate the sorting function (multithreaded)*/
QSORT_GENERATE_QSORTMT(sort_floats_mt, float, comp_floats, 701 * 2, 20000);
/* generate the sorting function (singlethreaded)*/
QSORT_GENERATE_QSORT(sort_floats, float, comp_floats, 701 * 2);
/* prepare a search sorted function */
QSORT_GENERATE_SEARCH(search_floats, float, float, comp_floats);

/* do the comparison between two data elements */
static int comp_floats_qsort(const void *_a, const void *_b)
{
    const float *a = _a;
    const float *b = _b;

    if (*a < *b) return -1;
    if (*a > *b) return +1;
    return 0;
}

/* generate a random array of floats */
float * generate_random_array(size_t n)
{
    /* allocate mem for the array */
    float *arr = malloc(sizeof(float) * n);
    /* whoopsie */
    if (!arr)
        error("buy more ram");
    /* fill it with random numbers */
    for (size_t i = 0; i < n; i++)
        arr[i] = rand();

    /* return the array */
    return arr;
}

/* duplicate an array */
void * duplicate(void *arr, size_t size)
{
    /* allocate mem */
    void *arr2 = malloc(size);
    /* whoopsie */
    if (!arr)
        error("buy more ram");
    /* copy contents */
    memcpy(arr2, arr, size);
    /* return the pointer to the newly created array */
    return arr2;
}




/* main program entry */
int main(void)
{
    /* size of the data set */
    size_t n = 10000000;

    /* create two identical data sets */
    float *arr1 = generate_random_array(n);
    float *arr2 = duplicate(arr1, sizeof(*arr1) * n);
    float *arr3 = duplicate(arr1, sizeof(*arr1) * n);

    /* show how long it took to sort the array of random numbers */
    timeit("sorting_mylib", 1)
        sort_floats(arr1, 0, n - 1, 0);
    /* show how long it took to sort the array of random numbers that
     * is already sorted */
    timeit("sorting_mylib_sorted", 1)
        sort_floats(arr1, 0, n - 1, 0);


    /* show how long it took to sort the array of random numbers */
    timeit("sorting_mt_mylib", 1)
        sort_floats_mt(arr2, 0, n - 1, 0);
    /* show how long it took to sort the array of random numbers that
     * is already sorted */
    timeit("sorting_mt_mylib_sorted", 1)
        sort_floats_mt(arr2, 0, n - 1, 0);


    /* show how long it took to sort the array of random numbers */
    timeit("sorting_stdlib", 1)
        qsort(arr3, n, sizeof(float), comp_floats_qsort);
    /* show how long it took to sort the array of random numbers that
     * is already sorted */
    timeit("sorting_stdlib_sorted", 1)
        qsort(arr3, n, sizeof(float), comp_floats_qsort);


    return 0;
}
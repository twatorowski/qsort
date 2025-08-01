/**
 * @file utils.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-06-24
 *
 * @copyright Copyright (c) 2025
**/

#ifndef UTILS_H
#define UTILS_H

/* macro for turning x into  the "x" */
#define stringize(x)        __stringize(x)
#define __stringize(x)      #x

/* line number in string form */
#define __LINE_STRING__     stringize(__LINE__)

/* return the smaller of two values */
#define min(a, b)                                                           \
  ({ __auto_type _a = (a);                                                  \
     __auto_type _b = (b);                                                  \
    _a < _b ? _a : _b; })

/* return the bigger of two values */
#define max(a, b)                                                           \
  ({ __auto_type _a = (a);                                                  \
     __auto_type _b = (b);                                                  \
    _a > _b ? _a : _b; })

/* get the number of elements in an array */
#define elems(x)        (sizeof(x) / sizeof(x[0]))
/* get the pointer to the end of the array (i.e. first element after
 * the array ends) */
#define aend(x)         ((x) + elems(x))


/** macro fot swapping two things together */
#define swap(a, b)          \
    do { __auto_type temp = (a); (a) = (b); (b) = temp; } while(0);


/* foreach version that works with the variable profived from the outside */
#define __foreach2(ptr, array)                                              \
    for (ptr = array; ptr != array + elems(array); ptr++)

/* foreach version that works with local pointer */
#define __foreach3(type, ptr, array)                                        \
    for (type ptr = array; ptr != array + elems(array); ptr++)

/* macro for getting the correct foreach macro */
#define __get_macro(_0, _1, _2, NAME, ...) NAME
#define foreach(...)                                                        \
    __get_macro(__VA_ARGS__, __foreach3, __foreach2)(__VA_ARGS__)


#endif /* UTILS_H */

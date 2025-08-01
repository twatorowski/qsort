/**
 * @file error.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-07-21
 *
 * @copyright Copyright (c) 2025
**/

#ifndef UTILS_ERROR_H
#define UTILS_ERROR_H

// #include "utils/log.h"

/* print error message and abort the execution */
#define error(fmt, ...)                                                 \
    do {                                                                \
        /* log the error message */                                     \
        log(LOG_ERROR, fmt, ## __VA_ARGS__);                            \
        /* prevent further exetution */                                 \
        abort();                                                        \
    /* simulate no-return function :-) */                               \
    } while (1)



#endif /* UTILS_ERROR_H */

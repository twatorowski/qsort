/**
 * @file log.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-05-22
 *
 * @copyright Copyright (c) 2025
**/

#ifndef UTILS_LOG_H
#define UTILS_LOG_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

#include "utils/utils.h"

/** levels of logging  */
#define LOG_DEBUG                                          1
#define LOG_INFO                                           10
#define LOG_WARN                                           20
#define LOG_ERROR                                          30

/* this is a fix for LOG being defined with no value */
#if ~(~LOG + 0) == 0 && ~(~LOG + 1) == 1
    /* we want to override the value of the debug */
    #undef LOG
    /* here we asume that no value means user wants everything */
    #define LOG LOG_DEBUG
#endif

/* logging string prefix (file_name:line, time.msec, level) */
#define LOG_MSG_PRFX                                                        \
    "[" __FILE__ ":"__LINE_STRING__ " %s.%03d %s] "

/* logging string postfix */
#define LOG_MSG_POFX                                                        \
    "\n"

/* logging enabled? */
#ifdef LOG
    /* logging function */
    #define log(lvl, fmt, ...)                                              \
        do {                                                                \
            /* level too low */                                             \
            if ((lvl) < LOG)                                                \
                break;                                                      \
            /* placeholder for the level string */                          \
            const char *__lstr;                                             \
            /* convert the level to the string repr */                      \
            switch (lvl) {                                                  \
            case LOG_DEBUG: __lstr = "\033[97;1m"  "DEBUG""\033[0m"; break; \
            case LOG_INFO:  __lstr = "\033[94;1m"  " INFO""\033[0m"; break; \
            case LOG_WARN:  __lstr = "\033[93;1m"  " WARN""\033[0m"; break; \
            case LOG_ERROR: __lstr = "\033[91;1;4m""ERROR""\033[0m"; break; \
            default: __lstr = ""; break;                                    \
            }                                                               \
            /* time */                                                      \
            struct timeval __tv; gettimeofday(&__tv, 0);                    \
            /* buffer for rendering the time string */                      \
            char __time[32];                                                \
            /* get the time string into the __time */                       \
            strftime(__time, sizeof(__time), "%T", localtime(&__tv.tv_sec));\
                                                                            \
            /* print the message */                                         \
            fprintf(stderr, LOG_MSG_PRFX fmt LOG_MSG_POFX,                  \
                __time, (int)(__tv.tv_usec / 1000),                         \
                __lstr, ## __VA_ARGS__);                                    \
        } while (0)


    /* different log levels */
    #define log_d(fmt, ...) log(LOG_DEBUG, fmt, ## __VA_ARGS__)
    #define log_i(fmt, ...) log(LOG_INFO, fmt, ## __VA_ARGS__)
    #define log_w(fmt, ...) log(LOG_WARN, fmt, ## __VA_ARGS__)
    #define log_e(fmt, ...) log(LOG_ERROR, fmt, ## __VA_ARGS__)
/* logging is disabled */
#else
    #define log(fmt, ...)

    /* different log levels */
    #define log_d(fmt, ...)
    #define log_i(fmt, ...)
    #define log_w(fmt, ...)
    #define log_e(fmt, ...)
#endif

#endif /* UTILS_LOG_H */

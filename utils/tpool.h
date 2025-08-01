/**
 * @file tpool.h
 * @author Tomasz Watorowski (tomasz.watorowski@gmail.com)
 * @date 2025-07-08
 * 
 * @copyright Copyright (c) 2025
**/

#ifndef TPOOL_H
#define TPOOL_H

#include <pthread.h>

/* create a thread on a thread pool */
int tpool_create(pthread_t *th, const pthread_attr_t *attr,
    void *(*func)(void *), void *arg, int wait);

/* join the thread from the thread pool */
int tpool_join(pthread_t th, void **ret_ptr);

#endif /* TPOOL_H */

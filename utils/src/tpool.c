#include <stdio.h>
#include <pthread.h>

#define LOG LOG_WARN
#include "utils/log.h"

/* number of threads that are running */
static int threads_num = 32;
/* mutex for accessing the number of threads variable */
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
/* condition for waiting on the value to change */
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;


/* create a thread on a thread pool */
int tpool_create(pthread_t *th, const pthread_attr_t *attr,
    void *(*func)(void *), void *arg, int wait)
{
    /* are we successful in creating a thread*/
    int success = 0;

    /* for logging purposes track the number of threads */
    #if LOG
        int tleft;
    #endif

    /* wait fot the access to the semaphore */
    pthread_mutex_lock(&mutex);
    /* loop until the condition is signalled, mutex will be released
     * when we wait and be locked when the condition is signalled and we
     * continue with the execution */
    while (threads_num == 0 && wait)
        pthread_cond_wait(&cond, &mutex);

    /* we are able to start the thread because there is still place in the pool */
    if (threads_num)
        success = 1, threads_num--;

    /* consume one 'credit' */
    #if LOG
        tleft = threads_num;
    #endif
    /* release the semaphore access */
    pthread_mutex_unlock(&mutex);

    /* unable to start the thread*/
    if (!success)
        return -1;

    /* log the number of threads*/
    log_d("thread created, threds left in pool = %d", tleft);
    /* create the thread */
    return pthread_create(th, attr, func, arg);
}

/* join the thread from the thread pool */
int tpool_join(pthread_t th, void **ret_ptr)
{
    /* wait for the thread to finish */
    int ret_val = pthread_join(th, ret_ptr);
    /* trac the number of threads for logging purposes */
    #if LOG
        int tleft;
    #endif

    /* lock the access to the threads_nm variable */
    pthread_mutex_lock(&mutex);

    /* return one 'credit' */
    threads_num++;

    /* get the number of threads for the logging purposes */
    #if LOG
        tleft = threads_num;
    #endif
    /* signal other guys that may be waiting */
    pthread_cond_signal(&cond);
    /* release the access */
    pthread_mutex_unlock(&mutex);


    /* log the number of threads*/
    log_d("thread stoped, threds left in pool = %d", tleft);

    /* return whatever pthreadjoin has given us */
    return ret_val;
}
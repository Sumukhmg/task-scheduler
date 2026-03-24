#ifndef FUTURE_H
#define FUTURE_H

#include <pthread.h>

typedef struct {

    void *result;

    int completed;

    pthread_mutex_t mutex;

    pthread_cond_t cond;

} future_t;

void future_init(future_t *f);

void future_set(future_t *f, void *result);

void *future_get(future_t *f);

#endif

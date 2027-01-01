#include <stdio.h>
#include <pthread.h>
#include <sched.h>

#define ITERATIONS 1000000

static int counter = 0;

#ifdef USE_MUTEX
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#endif

void *worker(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
#ifdef USE_MUTEX
        pthread_mutex_lock(&lock);
#endif

        int temp = counter;

#ifndef USE_MUTEX
        if (i % 1000 == 0)
            sched_yield();
#endif

        counter = temp + 1;

#ifdef USE_MUTEX
        pthread_mutex_unlock(&lock);
#endif
    }

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    if (pthread_create(&t1, NULL, worker, NULL) != 0)
        return 1;

    if (pthread_create(&t2, NULL, worker, NULL) != 0)
    {
        pthread_join(t1, NULL);
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Expected counter: %d\n", 2 * ITERATIONS);
    printf("Actual counter  : %d\n", counter);

#ifdef USE_MUTEX
    pthread_mutex_destroy(&lock);
#endif

    return 0;
}

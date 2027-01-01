#include <stdio.h>
#include <pthread.h>

static pthread_mutex_t mutex_a =
    PTHREAD_MUTEX_INITIALIZER;

static pthread_mutex_t mutex_b =
    PTHREAD_MUTEX_INITIALIZER;

#ifdef DEMO_DEADLOCK
static pthread_barrier_t barrier;
#endif

void *worker(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_t *first = &mutex_a;
    pthread_mutex_t *second = &mutex_b;

#ifdef DEMO_DEADLOCK
    if (id == 2)
    {
        first = &mutex_b;
        second = &mutex_a;
    }
#endif

    pthread_mutex_lock(first);

    printf("Thread %d acquired first mutex\n", id);
    fflush(stdout);

#ifdef DEMO_DEADLOCK
    pthread_barrier_wait(&barrier);
#endif

    printf("Thread %d waiting for second mutex\n", id);
    fflush(stdout);

    pthread_mutex_lock(second);

    printf("Thread %d acquired both mutexes\n", id);

    pthread_mutex_unlock(second);
    pthread_mutex_unlock(first);

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

#ifdef DEMO_DEADLOCK
    if (pthread_barrier_init(&barrier, NULL, 2) != 0)
        return 1;
#endif

    if (pthread_create(&t1, NULL, worker, &id1) != 0)
        return 1;

    if (pthread_create(&t2, NULL, worker, &id2) != 0)
        return 1;

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

#ifdef DEMO_DEADLOCK
    pthread_barrier_destroy(&barrier);
#endif

    pthread_mutex_destroy(&mutex_a);
    pthread_mutex_destroy(&mutex_b);

    printf("Both threads completed successfully\n");

    return 0;
}

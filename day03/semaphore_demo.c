#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define THREAD_COUNT 4

static sem_t slots;

void *worker(void *arg)
{
    int id = *(int *)arg;
    int rc;

    printf("Thread %d waiting\n", id);

    do
    {
        rc = sem_wait(&slots);
    }
    while (rc == -1 && errno == EINTR);

    if (rc == -1)
    {
        perror("sem_wait");
        return arg;
    }

    printf("Thread %d acquired resource\n", id);

    sleep(3);

    printf("Thread %d releasing resource\n", id);

    if (sem_post(&slots) == -1)
    {
        perror("sem_post");
        return arg;
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT] = {1, 2, 3, 4};
    int created = 0;
    int failed = 0;

    if (sem_init(&slots, 0, 2) == -1)
    {
        perror("sem_init");
        return 1;
    }

    for (int i = 0; i < THREAD_COUNT; i++)
    {
        int rc = pthread_create(&threads[i], NULL,
                                worker, &ids[i]);

        if (rc != 0)
        {
            fprintf(stderr, "%s\n", strerror(rc));
            failed = 1;
            break;
        }

        created++;
    }

    for (int i = 0; i < created; i++)
    {
        void *result = NULL;

        if (pthread_join(threads[i], &result) != 0 ||
            result != NULL)
            failed = 1;
    }

    sem_destroy(&slots);

    printf("All created threads completed\n");

    return failed;
}

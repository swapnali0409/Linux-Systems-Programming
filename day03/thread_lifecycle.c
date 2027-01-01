#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

void *joinable_worker(void *arg)
{
    int *value = arg;

    printf("Joinable thread started\n");

    sleep(2);

    *value = *value * 2;

    return value;
}

void *detached_worker(void *arg)
{
    (void)arg;

    printf("Detached thread started\n");

    sleep(3);

    printf("Detached thread completed\n");

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    int value = 25;
    void *result;
    int rc;

    rc = pthread_create(&t1, NULL,
                        joinable_worker, &value);

    if (rc != 0)
    {
        fprintf(stderr, "%s\n", strerror(rc));
        return 1;
    }

    rc = pthread_join(t1, &result);

    if (rc != 0)
    {
        fprintf(stderr, "%s\n", strerror(rc));
        return 1;
    }

    printf("Thread result: %d\n", *(int *)result);

    rc = pthread_create(&t2, NULL,
                        detached_worker, NULL);

    if (rc != 0)
    {
        fprintf(stderr, "%s\n", strerror(rc));
        return 1;
    }

    rc = pthread_detach(t2);

    if (rc != 0)
    {
        fprintf(stderr, "%s\n", strerror(rc));
        return 1;
    }

    printf("Main thread completed\n");

    pthread_exit(NULL);
}

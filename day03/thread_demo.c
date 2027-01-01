#define _GNU_SOURCE

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

void *worker(void *arg)
{
    const char *name = arg;

    printf("%s | PID: %d | TID: %d\n",
           name, getpid(), gettid());

    sleep(10);

    printf("%s completed\n", name);

    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    int result;

    printf("Main | PID: %d | TID: %d\n",
           getpid(), gettid());

    result = pthread_create(&t1, NULL,
                            worker, "Thread 1");

    if (result != 0)
    {
        fprintf(stderr, "%s\n", strerror(result));
        return 1;
    }

    result = pthread_create(&t2, NULL,
                            worker, "Thread 2");

    if (result != 0)
    {
        fprintf(stderr, "%s\n", strerror(result));
        pthread_join(t1, NULL);
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("All threads completed\n");

    return 0;
}

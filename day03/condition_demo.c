#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

static int data = 0;
static int ready = 0;

static pthread_mutex_t lock =
    PTHREAD_MUTEX_INITIALIZER;

static pthread_cond_t condition =
    PTHREAD_COND_INITIALIZER;

void *consumer(void *arg)
{
    (void)arg;

    pthread_mutex_lock(&lock);

    while (ready == 0)
    {
        printf("Consumer waiting for data...\n");

        pthread_cond_wait(&condition, &lock);
    }

    printf("Consumer received data: %d\n", data);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void)
{
    pthread_t thread;

    if (pthread_create(&thread, NULL,
                       consumer, NULL) != 0)
        return 1;

    sleep(2);

    pthread_mutex_lock(&lock);

    data = 100;
    ready = 1;

    printf("Producer generated data: %d\n", data);

    pthread_cond_signal(&condition);

    pthread_mutex_unlock(&lock);

    if (pthread_join(thread, NULL) != 0)
        return 1;

    pthread_cond_destroy(&condition);
    pthread_mutex_destroy(&lock);

    return 0;
}

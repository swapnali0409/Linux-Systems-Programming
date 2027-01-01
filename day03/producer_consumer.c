#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define QUEUE_SIZE 3
#define TOTAL_ITEMS 8

static int queue[QUEUE_SIZE];

static int front = 0;
static int rear = 0;
static int count = 0;
static int producer_done = 0;

static pthread_mutex_t lock =
    PTHREAD_MUTEX_INITIALIZER;

static pthread_cond_t not_empty =
    PTHREAD_COND_INITIALIZER;

static pthread_cond_t not_full =
    PTHREAD_COND_INITIALIZER;

void *producer(void *arg)
{
    (void)arg;

    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        pthread_mutex_lock(&lock);

        while (count == QUEUE_SIZE)
        {
            printf("Queue full: Producer waiting\n");

            pthread_cond_wait(&not_full, &lock);
        }

        queue[rear] = i;

        rear = (rear + 1) % QUEUE_SIZE;

        count++;

        printf("Produced: %d | Queue count: %d\n",
               i, count);

        pthread_cond_signal(&not_empty);

        pthread_mutex_unlock(&lock);
    }

    pthread_mutex_lock(&lock);

    producer_done = 1;

    pthread_cond_broadcast(&not_empty);

    pthread_mutex_unlock(&lock);

    return NULL;
}

void *consumer(void *arg)
{
    (void)arg;

    while (1)
    {
        pthread_mutex_lock(&lock);

        while (count == 0 && !producer_done)
        {
            printf("Queue empty: Consumer waiting\n");

            pthread_cond_wait(&not_empty, &lock);
        }

        if (count == 0 && producer_done)
        {
            pthread_mutex_unlock(&lock);
            break;
        }

        int item = queue[front];

        front = (front + 1) % QUEUE_SIZE;

        count--;

        printf("Consumed: %d | Queue count: %d\n",
               item, count);

        pthread_cond_signal(&not_full);

        pthread_mutex_unlock(&lock);

        sleep(1);
    }

    return NULL;
}

int main(void)
{
    pthread_t p, c;

    if (pthread_create(&c, NULL,
                       consumer, NULL) != 0)
        return 1;

    if (pthread_create(&p, NULL,
                       producer, NULL) != 0)
    {
        pthread_mutex_lock(&lock);
        producer_done = 1;
        pthread_cond_broadcast(&not_empty);
        pthread_mutex_unlock(&lock);

        pthread_join(c, NULL);
        return 1;
    }

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);

    printf("Final queue count: %d\n", count);
    printf("All items processed successfully\n");

    return 0;
}

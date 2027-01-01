#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <mqueue.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    char name[64];

    snprintf(name, sizeof(name),
             "/learning_queue_%d", getpid());

    struct mq_attr attr = {0};

    attr.mq_maxmsg = 4;
    attr.mq_msgsize = 64;

    mqd_t mq = mq_open(name,
                      O_CREAT | O_EXCL | O_RDWR,
                      0600, &attr);

    if (mq == (mqd_t)-1)
    {
        perror("mq_open");
        return 1;
    }

    mq_unlink(name);

    const char normal[] = "Normal sensor reading";
    const char critical[] = "Critical security alert";

    if (mq_send(mq, normal,
                sizeof(normal) - 1, 1) == -1 ||
        mq_send(mq, critical,
                sizeof(critical) - 1, 10) == -1)
    {
        perror("mq_send");
        mq_close(mq);
        return 1;
    }

    printf("Parent queued two messages\n");
    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        mq_close(mq);
        return 1;
    }

    if (pid == 0)
    {
        char buffer[65];
        unsigned int priority;

        for (int i = 0; i < 2; i++)
        {
            ssize_t bytes;

            do
            {
                bytes = mq_receive(mq, buffer,
                                   sizeof(buffer),
                                   &priority);
            }
            while (bytes == -1 && errno == EINTR);

            if (bytes == -1)
            {
                perror("mq_receive");
                mq_close(mq);
                return 1;
            }

            buffer[bytes] = '\0';

            printf("Received: %s | Priority: %u\n",
                   buffer, priority);
        }

        mq_close(mq);

        return 0;
    }

    mq_close(mq);

    int status;
    pid_t result;

    do
    {
        result = waitpid(pid, &status, 0);
    }
    while (result == -1 && errno == EINTR);

    if (result == -1 ||
        !WIFEXITED(status) ||
        WEXITSTATUS(status) != 0)
        return 1;

    printf("Message communication completed\n");

    return 0;
}

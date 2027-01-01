#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    int fd[2];

    if (pipe(fd) == -1)
    {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        return 1;
    }

    if (pid == 0)
    {
        close(fd[1]);

        char buffer[100];
        ssize_t bytes;

        printf("Child received: ");

        while (1)
        {
            bytes = read(fd[0], buffer,
                         sizeof(buffer));

            if (bytes > 0)
            {
                fwrite(buffer, 1, bytes, stdout);
            }
            else if (bytes == 0)
            {
                break;
            }
            else if (errno != EINTR)
            {
                perror("read");
                close(fd[0]);
                return 1;
            }
        }

        printf("\n");

        close(fd[0]);
    }
    else
    {
        close(fd[0]);

        const char message[] = "Hello from parent";

        printf("Parent sending message\n");
        fflush(stdout);

        ssize_t bytes = write(fd[1], message,
                              sizeof(message) - 1);

        close(fd[1]);

        waitpid(pid, NULL, 0);

        if (bytes != sizeof(message) - 1)
        {
            fprintf(stderr, "Pipe write failed\n");
            return 1;
        }

        printf("Communication completed\n");
    }

    return 0;
}

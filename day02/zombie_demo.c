#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }
    else if (pid == 0)
    {
        printf("Child PID: %d\n", getpid());
        printf("Child is terminating\n");

        return 0;
    }
    else
    {
        printf("Parent PID: %d\n", getpid());
        printf("Parent sleeping for 20 seconds\n");

        sleep(20);

        if (waitpid(pid, NULL, 0) == -1)
        {
            perror("waitpid failed");
            return 1;
        }

        printf("Zombie process reaped\n");
    }

    return 0;
}

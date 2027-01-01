#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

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
        printf("Original Parent PID: %d\n", getppid());

        sleep(6);

        printf("New Parent PID: %d\n", getppid());
        printf("Child completed\n");
    }
    else
    {
        sleep(2);

        printf("Parent PID: %d\n", getpid());
        printf("Parent terminating...\n");
    }

    return 0;
}

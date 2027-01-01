#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        sleep(5);
        _exit(25);
    }

    int status;

    while (1)
    {
        pid_t result = waitpid(pid, &status, WNOHANG);

        if (result == 0)
        {
            printf("Parent performing other work\n");
            sleep(1);
        }
        else if (result < 0)
        {
            if (errno == EINTR)
                continue;

            perror("waitpid");
            return 1;
        }
        else
        {
            if (WIFEXITED(status))
                printf("Child exit status: %d\n",
                       WEXITSTATUS(status));

            break;
        }
    }

    return 0;
}

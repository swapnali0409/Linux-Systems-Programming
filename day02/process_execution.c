#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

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
        printf("Child executing command\n");
        fflush(stdout);

        execl("/bin/date", "date", (char *)NULL);

        perror("execl failed");
        _exit(127);
    }
    else
    {
        int status;

        printf("Parent waiting for child\n");

        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid failed");
            return 1;
        }

        if (WIFEXITED(status))
        {
            printf("Child exit status: %d\n",
                   WEXITSTATUS(status));
        }

        printf("Parent completed\n");
    }

    return 0;
}

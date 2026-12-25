#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    printf("Before redirection\n");
    fflush(stdout);

    int fd = open("output.txt",
                  O_WRONLY | O_CREAT | O_TRUNC,
                  0644);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    if (dup2(fd, STDOUT_FILENO) == -1)
    {
        perror("dup2");
        close(fd);
        return 1;
    }

    close(fd);

    printf("This message is redirected to file\n");
    printf("Learning Linux System Programming\n");

    fflush(stdout);

    return 0;
}

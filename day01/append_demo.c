#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void)
{
    const char *message = "New security event recorded\n";

    int fd = open("data.txt",
                  O_WRONLY | O_APPEND | O_CREAT,
                  0644);

    if (fd == -1)
    {
        perror("Open failed");
        return 1;
    }

    ssize_t bytes = write(fd, message, strlen(message));

    if (bytes == -1)
    {
        perror("Write failed");
        close(fd);
        return 1;
    }

    if ((size_t)bytes != strlen(message))
    {
        fprintf(stderr, "Incomplete write\n");
        close(fd);
        return 1;
    }

    printf("Data appended successfully\n");

    close(fd);

    return 0;
}

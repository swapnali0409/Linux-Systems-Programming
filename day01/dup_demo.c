#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void)
{
    int fd = open("dup_data.txt",
                  O_WRONLY | O_CREAT | O_TRUNC,
                  0644);

    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    int newfd = dup(fd);

    if (newfd == -1)
    {
        perror("dup");
        close(fd);
        return 1;
    }

    printf("Original FD: %d\n", fd);
    printf("Duplicate FD: %d\n", newfd);

    const char *msg1 = "Written using original FD\n";
    const char *msg2 = "Written using duplicate FD\n";

    write(fd, msg1, strlen(msg1));
    write(newfd, msg2, strlen(msg2));

    close(fd);
    close(newfd);

    return 0;
}

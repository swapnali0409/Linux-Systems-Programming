#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    char buffer[100];

    int fd = open("data.txt", O_RDONLY);

    if (fd == -1)
    {
        perror("File open failed");
        return 1;
    }

    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes == -1)
    {
        perror("Read failed");
        close(fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("File Descriptor: %d\n", fd);
    printf("Bytes Read: %zd\n", bytes);
    printf("Data: %s", buffer);

    close(fd);

    return 0;
}

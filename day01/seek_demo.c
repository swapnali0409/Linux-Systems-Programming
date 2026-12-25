#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    char buffer[6];

    int fd = open("data.txt", O_RDONLY);

    if (fd == -1)
    {
        perror("Open failed");
        return 1;
    }

    ssize_t bytes = read(fd, buffer, 5);

    if (bytes == -1)
    {
        perror("Read failed");
        close(fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("First 5 bytes: %s\n", buffer);

    off_t position = lseek(fd, 0, SEEK_CUR);

    if (position == -1)
    {
        perror("lseek failed");
        close(fd);
        return 1;
    }

    printf("Current offset: %lld\n",
           (long long)position);

    if (lseek(fd, 9, SEEK_SET) == -1)
    {
        perror("lseek failed");
        close(fd);
        return 1;
    }

    bytes = read(fd, buffer, 5);

    if (bytes == -1)
    {
        perror("Read failed");
        close(fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("Data at offset 9: %s\n", buffer);

    close(fd);

    return 0;
}

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char buffer[100];

    int fd = open("/dev/netguard_status", O_RDONLY);

    if (fd == -1)
    {
        perror("Device open failed");
        return 1;
    }

    printf("Device opened successfully\n");
    printf("File Descriptor: %d\n", fd);

    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes == -1)
    {
        perror("Device read failed");
        close(fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("Bytes received: %zd\n", bytes);
    printf("Kernel response: %s", buffer);

    close(fd);

    return 0;
}

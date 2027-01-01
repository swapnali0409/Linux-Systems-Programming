#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr,
                "Usage: %s read|write fifo_path\n",
                argv[0]);

        return 1;
    }

    if (strcmp(argv[1], "read") == 0)
    {
        int fd = open(argv[2], O_RDONLY);

        if (fd == -1)
        {
            perror("open");
            return 1;
        }

        char buffer[128];
        ssize_t bytes;

        printf("Received: ");

        while (1)
        {
            bytes = read(fd, buffer, sizeof(buffer));

            if (bytes > 0)
                fwrite(buffer, 1, bytes, stdout);
            else if (bytes == 0)
                break;
            else if (errno != EINTR)
            {
                perror("read");
                close(fd);
                return 1;
            }
        }

        printf("\n");

        close(fd);
    }
    else if (strcmp(argv[1], "write") == 0)
    {
        int fd = open(argv[2], O_WRONLY);

        if (fd == -1)
        {
            perror("open");
            return 1;
        }

        const char message[] = "Industrial security event";

        ssize_t bytes = write(fd, message,
                              sizeof(message) - 1);

        close(fd);

        if (bytes != sizeof(message) - 1)
        {
            fprintf(stderr, "Write failed\n");
            return 1;
        }

        printf("Message sent successfully\n");
    }
    else
    {
        fprintf(stderr, "Invalid operation\n");
        return 1;
    }

    return 0;
}

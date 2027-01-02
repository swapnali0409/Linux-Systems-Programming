#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8086

int main(void)
{
    int sock_fd;
    struct sockaddr_in server = {0};
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock_fd == -1)
    {
        perror("socket");
        return 1;
    }

    struct timeval timeout = {5, 0};

    if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO,
                   &timeout, sizeof(timeout)) == -1)
    {
        perror("setsockopt");
        close(sock_fd);
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &server.sin_addr) != 1)
    {
        fprintf(stderr, "Invalid address\n");
        close(sock_fd);
        return 1;
    }

    const char *message =
        "Temperature: 25 C, Humidity: 60 percent";

    if (sendto(sock_fd, message, strlen(message), 0,
               (struct sockaddr *)&server,
               sizeof(server)) == -1)
    {
        perror("sendto");
        close(sock_fd);
        return 1;
    }

    printf("Sensor data sent\n");

    ssize_t bytes = recvfrom(
        sock_fd,
        buffer,
        sizeof(buffer) - 1,
        0,
        NULL,
        NULL
    );

    if (bytes == -1)
    {
        perror("recvfrom");
        close(sock_fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("Server response: %s\n", buffer);

    close(sock_fd);

    return 0;
}

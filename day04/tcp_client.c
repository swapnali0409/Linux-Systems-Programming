#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8085

int main(void)
{
    int sock_fd;
    struct sockaddr_in server = {0};
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (sock_fd == -1)
    {
        perror("socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &server.sin_addr) != 1)
    {
        fprintf(stderr, "Invalid IP address\n");
        close(sock_fd);
        return 1;
    }

    if (connect(sock_fd, (struct sockaddr *)&server,
                sizeof(server)) == -1)
    {
        perror("connect");
        close(sock_fd);
        return 1;
    }

    printf("Connected to server\n");

    const char *message = "Hello from TCP client";

    size_t sent = 0;
    size_t length = strlen(message);
    ssize_t bytes;

    while (sent < length)
    {
        bytes = send(sock_fd, message + sent,
                     length - sent, MSG_NOSIGNAL);

        if (bytes < 0 && errno == EINTR)
            continue;

        if (bytes <= 0)
        {
            fprintf(stderr, "Send failed\n");
            close(sock_fd);
            return 1;
        }

        sent += bytes;
    }

    printf("Message sent\n");

    if (shutdown(sock_fd, SHUT_WR) == -1)
    {
        perror("shutdown");
        close(sock_fd);
        return 1;
    }

    printf("Server response: ");

    while ((bytes = recv(sock_fd, buffer,
                         sizeof(buffer), 0)) != 0)
    {
        if (bytes < 0)
        {
            if (errno == EINTR)
                continue;

            perror("recv");
            close(sock_fd);
            return 1;
        }

        fwrite(buffer, 1, bytes, stdout);
    }

    printf("\n");

    close(sock_fd);

    return 0;
}

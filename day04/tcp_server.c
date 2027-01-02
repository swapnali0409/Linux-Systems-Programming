#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8085

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in address = {0};
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        return 1;
    }

    int option = 1;

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
                   &option, sizeof(option)) == -1)
    {
        perror("setsockopt");
        close(server_fd);
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) == -1)
    {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) == -1)
    {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server listening on 127.0.0.1:%d\n", PORT);
    printf("Waiting for client...\n");

    client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == -1)
    {
        perror("accept");
        close(server_fd);
        return 1;
    }

    printf("Client connected\n");

    ssize_t bytes;

    while ((bytes = recv(client_fd, buffer,
                         sizeof(buffer), 0)) != 0)
    {
        if (bytes < 0)
        {
            if (errno == EINTR)
                continue;

            perror("recv");
            close(client_fd);
            close(server_fd);
            return 1;
        }

        printf("Received: ");
        fwrite(buffer, 1, bytes, stdout);
        printf("\n");
    }

    const char *reply = "Message received by server";

    size_t sent = 0;
    size_t length = strlen(reply);

    while (sent < length)
    {
        bytes = send(client_fd, reply + sent,
                     length - sent, MSG_NOSIGNAL);

        if (bytes < 0 && errno == EINTR)
            continue;

        if (bytes <= 0)
        {
            fprintf(stderr, "Send failed\n");
            close(client_fd);
            close(server_fd);
            return 1;
        }

        sent += bytes;
    }

    close(client_fd);
    close(server_fd);

    printf("Server completed\n");

    return 0;
}

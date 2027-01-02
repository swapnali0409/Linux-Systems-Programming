#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8086

int main(void)
{
    int sock_fd;

    struct sockaddr_in server = {0};
    struct sockaddr_in client = {0};

    socklen_t client_len = sizeof(client);

    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock_fd == -1)
    {
        perror("socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(sock_fd, (struct sockaddr *)&server,
             sizeof(server)) == -1)
    {
        perror("bind");
        close(sock_fd);
        return 1;
    }

    printf("UDP server running on port %d\n", PORT);
    printf("Waiting for datagram...\n");

    ssize_t bytes = recvfrom(
        sock_fd,
        buffer,
        sizeof(buffer) - 1,
        0,
        (struct sockaddr *)&client,
        &client_len
    );

    if (bytes == -1)
    {
        perror("recvfrom");
        close(sock_fd);
        return 1;
    }

    buffer[bytes] = '\0';

    printf("Received: %s\n", buffer);

    char client_ip[INET_ADDRSTRLEN];

    if (inet_ntop(AF_INET, &client.sin_addr,
                  client_ip, sizeof(client_ip)) != NULL)
    {
        printf("Client IP: %s\n", client_ip);
    }

    printf("Client port: %u\n",
           (unsigned int)ntohs(client.sin_port));

    const char *reply = "Sensor data received";

    if (sendto(sock_fd, reply, strlen(reply), 0,
               (struct sockaddr *)&client,
               client_len) == -1)
    {
        perror("sendto");
        close(sock_fd);
        return 1;
    }

    close(sock_fd);

    printf("UDP server completed\n");

    return 0;
}

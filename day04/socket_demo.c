#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    int tcp_fd;
    int udp_fd;

    tcp_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (tcp_fd == -1)
    {
        perror("TCP socket");
        return 1;
    }

    printf("TCP socket created: FD = %d\n", tcp_fd);

    udp_fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (udp_fd == -1)
    {
        perror("UDP socket");
        close(tcp_fd);
        return 1;
    }

    printf("UDP socket created: FD = %d\n", udp_fd);

    printf("Process PID: %d\n", getpid());

    printf("Sleeping for 15 seconds...\n");

    fflush(stdout);

    sleep(15);

    close(tcp_fd);
    close(udp_fd);

    printf("Both sockets closed successfully\n");

    return 0;
}

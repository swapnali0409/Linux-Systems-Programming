#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <poll.h>
#include <sys/select.h>
#include <sys/epoll.h>

static void fail(const char *message)
{
    perror(message);
    exit(EXIT_FAILURE);
}

int main(void)
{
    int fd[2];
    char buffer[100];

    if (pipe(fd) == -1)
        fail("pipe");

    int flags = fcntl(fd[0], F_GETFL);

    if (flags == -1)
        fail("fcntl");

    if (fcntl(fd[0], F_SETFL,
              flags | O_NONBLOCK) == -1)
        fail("fcntl");

    printf("===== NONBLOCKING READ =====\n");

    ssize_t bytes = read(fd[0], buffer,
                         sizeof(buffer));

    if (bytes == -1 &&
        (errno == EAGAIN ||
         errno == EWOULDBLOCK))
    {
        printf("No data available. Read returned immediately.\n");
    }
    else if (bytes == -1)
    {
        fail("read");
    }

    printf("\n===== SELECT TIMEOUT =====\n");

    fd_set readfds;
    struct timeval timeout = {1, 0};

    FD_ZERO(&readfds);
    FD_SET(fd[0], &readfds);

    int result = select(fd[0] + 1,
                        &readfds,
                        NULL,
                        NULL,
                        &timeout);

    if (result == -1)
        fail("select");

    if (result == 0)
        printf("No data arrived within 1 second\n");

    printf("\nWriting data into pipe...\n");

    if (write(fd[1], "Hello", 5) != 5)
        fail("write");

    printf("\n===== SELECT =====\n");

    FD_ZERO(&readfds);
    FD_SET(fd[0], &readfds);

    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    result = select(fd[0] + 1, &readfds,
                    NULL, NULL, &timeout);

    if (result == -1)
        fail("select");

    if (result > 0 && FD_ISSET(fd[0], &readfds))
        printf("select: Data available\n");

    printf("\n===== POLL =====\n");

    struct pollfd pfd = {
        .fd = fd[0],
        .events = POLLIN
    };

    result = poll(&pfd, 1, 1000);

    if (result == -1)
        fail("poll");

    if (result > 0 && (pfd.revents & POLLIN))
        printf("poll: Data available\n");

    printf("\n===== EPOLL =====\n");

    int epfd = epoll_create1(EPOLL_CLOEXEC);

    if (epfd == -1)
        fail("epoll_create1");

    struct epoll_event event = {
        .events = EPOLLIN,
        .data.fd = fd[0]
    };

    if (epoll_ctl(epfd, EPOLL_CTL_ADD,
                  fd[0], &event) == -1)
        fail("epoll_ctl");

    struct epoll_event ready;

    result = epoll_wait(epfd, &ready,
                        1, 1000);

    if (result == -1)
        fail("epoll_wait");

    if (result > 0 && (ready.events & EPOLLIN))
        printf("epoll: Data available\n");

    bytes = read(fd[0], buffer,
                 sizeof(buffer) - 1);

    if (bytes == -1)
        fail("read");

    buffer[bytes] = '\0';

    printf("\nReceived: %s\n", buffer);

    close(epfd);
    close(fd[0]);
    close(fd[1]);

    return 0;
}

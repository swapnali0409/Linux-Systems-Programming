#include <stdio.h>
#include <unistd.h>
#include <signal.h>

static volatile sig_atomic_t running = 1;

void signal_handler(int sig)
{
    (void)sig;

    running = 0;
}

int main(void)
{
    struct sigaction sa = {0};

    sa.sa_handler = signal_handler;
    sa.sa_flags = 0;

    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGINT, &sa, NULL) == -1)
    {
        perror("SIGINT registration failed");
        return 1;
    }

    if (sigaction(SIGTERM, &sa, NULL) == -1)
    {
        perror("SIGTERM registration failed");
        return 1;
    }

    printf("Process PID: %d\n", getpid());

    while (running)
    {
        printf("Application running...\n");
        sleep(1);
    }

    printf("\nShutdown signal received\n");
    printf("Releasing resources...\n");
    printf("Application terminated safely\n");

    return 0;
}

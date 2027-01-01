#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("Original process PID: %d\n", getpid());
    printf("Executing ls command...\n");

    fflush(stdout);

    execl("/bin/ls", "ls", "-l", (char *)NULL);

    perror("execl failed");

    return 1;
}

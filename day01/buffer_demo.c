#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("Buffered output...");
    
    sleep(3);

    fflush(stdout);

    sleep(3);

    printf("\n");

    fflush(stdout);

    write(STDOUT_FILENO,
          "Unbuffered output\n", 18);

    return 0;
}

#include <stdio.h>
#include <unistd.h>

int main(void)
{
printf("Process ID: %ld\n", (long)getpid());
printf("Parant process ID: %ld\n", (long)getppid());
printf("Process is sleeping for 20 seconds.....\n");
sleep(20);
printf("Process completed\n");
return 0;
}

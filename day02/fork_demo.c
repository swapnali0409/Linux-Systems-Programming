#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
printf("Before fork: PID = %d\n", getpid());
fflush(stdout);
pid_t pid = fork();
if(pid < 0 )
{
perror("fork failed");
return 1;
}
else if (pid == 0)
{
printf("Child process\n");
printf("Child PID: %d\n",getpid());
printf("Parent PID: %d\n",getppid());
}
else
{
printf("Parent process\n");
printf("Parent PID: %d\n", getpid());
printf("Created child PID: %d\n",pid);
sleep(3);
}
return 0;
}

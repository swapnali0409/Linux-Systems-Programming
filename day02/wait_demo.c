#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void)
{
pid_t pid = fork();
if(pid<0)
{
perror("fork failed");
return 1;
}
else if (pid == 0)
{
printf("Child started: PID = %d\n",getpid());
sleep(5);
printf("Child completed its work\n");
exit(42);
}
else
{
int status ;
printf("Parent waiting for child...\n");
pid_t completed = wait(&status);
if (completed == -1)
{
perror("Wait failed");
return 1;
}
printf("Child %d terminated\n" , completed);
if(WIFEXITED(status))
{
printf("Child exit status: %d\n", WEXITSTATUS(status));
}
printf("Parent completed\n");
}
return 0;
}

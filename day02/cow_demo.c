#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
int main(void)
{
int x  = 10;
printf("Before fork: x = %d\n",x);
fflush(stdout);
pid_t pid = fork();
 if(pid < 0)
{
perror("fork failed");
return 1;
}

else if(pid == 0)
{
x = 20;
printf("Child: x = %d, address = %p\n", x, (void *)&x);
}
else
{
sleep(2);
printf("Parent: x = %d, address = %p\n", x, (void *)&x);
}
return 0;
}

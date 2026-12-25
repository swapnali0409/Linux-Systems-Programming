#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void)
{
int fd;
const char *message = "Learning Linux System Programming\n";
fd = open("data.txt",O_WRONLY | O_CREAT | O_TRUNC, 0644);
if(fd == -1)
{
perror("File open failed");
return 1;
}

printf("File Descriptor: %d\n", fd);
size_t length = strlen(message);
ssize_t result = write(fd, message, length);
if(result == -1)
{
perror("Write failed");
close(fd);
return 1;
}

if((size_t)result != length)
{
fprintf(stderr, "Incompete write\n");
close(fd);
return 1;
}
printf("Data written successfully\n");
close(fd);
return 0;
}


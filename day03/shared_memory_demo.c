#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    char name[64];

    snprintf(name, sizeof(name),
             "/linux_learning_%d", getpid());

    int fd = shm_open(name,
                      O_CREAT | O_EXCL | O_RDWR,
                      0600);

    if (fd == -1)
    {
        perror("shm_open");
        return 1;
    }

    if (ftruncate(fd, sizeof(int)) == -1)
    {
        perror("ftruncate");
        close(fd);
        shm_unlink(name);
        return 1;
    }

    int *shared = mmap(NULL,
                       sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED,
                       fd, 0);

    close(fd);

    if (shared == MAP_FAILED)
    {
        perror("mmap");
        shm_unlink(name);
        return 1;
    }

    shm_unlink(name);

    *shared = 10;

    printf("Before fork: %d\n", *shared);
    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        munmap(shared, sizeof(int));
        return 1;
    }

    if (pid == 0)
    {
        *shared = 20;

        printf("Child modified value: %d\n", *shared);
        fflush(stdout);

        munmap(shared, sizeof(int));

        _exit(0);
    }

    int status;
    pid_t result;

    do
    {
        result = waitpid(pid, &status, 0);
    }
    while (result == -1 && errno == EINTR);

    if (result == -1 ||
        !WIFEXITED(status) ||
        WEXITSTATUS(status) != 0)
    {
        fprintf(stderr, "Child execution failed\n");
        munmap(shared, sizeof(int));
        return 1;
    }

    printf("Parent sees value: %d\n", *shared);

    munmap(shared, sizeof(int));

    return 0;
}

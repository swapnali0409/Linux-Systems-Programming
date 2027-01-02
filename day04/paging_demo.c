#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>

#define SIZE (100UL * 1024 * 1024)

void print_faults(void)
{
    struct rusage usage;

    if (getrusage(RUSAGE_SELF, &usage) == 0)
    {
        printf("Minor page faults: %ld\n", usage.ru_minflt);
        printf("Major page faults: %ld\n", usage.ru_majflt);
        printf("Peak RSS: %ld KiB\n", usage.ru_maxrss);
    }
}

int main(void)
{
    long page_size = sysconf(_SC_PAGESIZE);

    if (page_size <= 0)
        return 1;

    printf("Page size: %ld bytes\n", page_size);

    printf("\nBefore allocation:\n");
    print_faults();

    volatile char *buffer = malloc(SIZE);

    if (buffer == NULL)
    {
        perror("malloc");
        return 1;
    }

    printf("\nAfter allocating 100 MiB:\n");
    print_faults();

    printf("\nAccessing each page...\n");

    for (size_t i = 0; i < SIZE; i += (size_t)page_size)
    {
        buffer[i] = 1;
    }

    printf("\nAfter accessing memory:\n");
    print_faults();

    free((void *)buffer);

    return 0;
}

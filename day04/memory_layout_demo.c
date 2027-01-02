#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_initialized = 10;

int global_uninitialized;

static const char constant[] = "NetGuard-RT";

int main(void)
{
    int local_variable = 20;

    static int static_variable = 30;

    int *heap_variable = malloc(sizeof(int));

    if (heap_variable == NULL)
    {
        perror("malloc");
        return 1;
    }

    *heap_variable = 40;

    printf("Process PID      : %d\n", getpid());

    printf("Data address     : %p\n",
           (void *)&global_initialized);

    printf("BSS address      : %p\n",
           (void *)&global_uninitialized);

    printf("Read-only address: %p\n",
           (const void *)constant);

    printf("Static address   : %p\n",
           (void *)&static_variable);

    printf("Stack address    : %p\n",
           (void *)&local_variable);

    printf("Heap address     : %p\n",
           (void *)heap_variable);

    fflush(stdout);

    sleep(15);

    free(heap_variable);

    return 0;
}

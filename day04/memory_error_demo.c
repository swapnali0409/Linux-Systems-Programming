#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <leak|uaf|double|overflow>\n",
               argv[0]);
        return 1;
    }

    int *ptr = malloc(5 * sizeof(int));

    if (ptr == NULL)
        return 1;

    if (strcmp(argv[1], "leak") == 0)
    {
        printf("Demonstrating memory leak\n");
        return 0;
    }

    if (strcmp(argv[1], "uaf") == 0)
    {
        ptr[0] = 100;

        free(ptr);

        printf("Value: %d\n", ptr[0]);
    }
    else if (strcmp(argv[1], "double") == 0)
    {
        free(ptr);
        free(ptr);
    }
    else if (strcmp(argv[1], "overflow") == 0)
    {
        ptr[5] = 100;
        free(ptr);
    }
    else
    {
        printf("Invalid argument\n");
        free(ptr);
        return 1;
    }

    return 0;
}

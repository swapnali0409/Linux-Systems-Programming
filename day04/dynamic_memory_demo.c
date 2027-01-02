#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *arr = malloc(5 * sizeof(int));

    if (arr == NULL)
    {
        perror("malloc");
        return 1;
    }

    printf("===== MALLOC =====\n");

    for (int i = 0; i < 5; i++)
    {
        arr[i] = (i + 1) * 10;
        printf("%d ", arr[i]);
    }

    printf("\n");

    printf("===== REALLOC =====\n");

    int *temp = realloc(arr, 8 * sizeof(int));

    if (temp == NULL)
    {
        perror("realloc");
        free(arr);
        return 1;
    }

    arr = temp;

    for (int i = 5; i < 8; i++)
    {
        arr[i] = (i + 1) * 10;
    }

    for (int i = 0; i < 8; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    free(arr);
    arr = NULL;

    printf("===== CALLOC =====\n");

    int *buffer = calloc(5, sizeof(int));

    if (buffer == NULL)
    {
        perror("calloc");
        return 1;
    }

    for (int i = 0; i < 5; i++)
    {
        printf("%d ", buffer[i]);
    }

    printf("\n");

    free(buffer);
    buffer = NULL;

    printf("All allocated memory released\n");

    return 0;
}

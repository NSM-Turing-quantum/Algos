#include <stdio.h>

void moveZero(int arr[], int n)
{
    int i, k = 0, temp;

    if (arr == NULL || n <= 1)
        return;

    for (i = 0; i < n; i++)
    {
        if (arr[i] != 0)
        {
            if (i != k)
            {
                temp = arr[i];
                arr[i] = arr[k];
                arr[k] = temp;
            }

            k++;
        }
    }
}

void printArray(int arr[], int n)
{
    int i;

    printf("[ ");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("]\n");
}

int main()
{
    int a1[] = {0, 1, 0, 2, 0, 3};
    int n = 6;

    printf("Array: ");
    printArray(a1, n);

    moveZero(a1, n);
    printf("Moved:   ");
    printArray(a1, n);

    printf("\n");

    int a2[] = {0, 0, 7};
    n = 3;

    printf("Array: ");
    printArray(a2, n);

    moveZero(a2, n);
    printf("Moved:   ");
    printArray(a2, n);

    return 0;
}

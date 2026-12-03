#include <stdio.h>

void sortArray(int arr[], int n)
{
    int left = 0, i = 0, temp;

    if (arr == NULL || n <= 1)
        return;

    for (i = 0; i < n; i++)
    {
        if (arr[i] == 0)
        {
            temp = arr[i];
            arr[i] = arr[left];
            arr[left] = temp;
            left++;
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
    int a1[] = {1, 0, 1, 0, 0, 1, 1, 0};
    int n = 8;

    printf("Array: ");
    printArray(a1, n);

    sortArray(a1, n);

    printf("Sorted:   ");
    printArray(a1, n);
    printf("\n");

    int a2[] = {1, 1, 0, 0};
    n = 4;

    printf("Array: ");
    printArray(a2, n);

    sortArray(a2, n);

    printf("Sorted:   ");
    printArray(a2, n);

    return 0;
}

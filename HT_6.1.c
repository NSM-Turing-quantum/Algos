#include <stdio.h>

int Length(int *arr, int size)
{
    if (size == 0)
        return 0;

    int cur_length = 1;
    int max_length = 1;

    for (int i = 1; i < size; i++)
    {
        if (arr[i] > arr[i - 1])
            cur_length++;
        else
            cur_length = 1;

        if (cur_length > max_length)
            max_length = cur_length;
    }

    return max_length;
}

void printArray(int *arr, int size)
{
    printf("[ ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("]");
}

int main()
{
    int arr1[] = {1, 2, 3, 4, 5, 6};
    int size = 6;
    printArray(arr1, size);
    printf(" -> %d\n", Length(arr1, size));

    int arr2[] = {1, 2, 3, 4, 6, 5};
    printArray(arr2, size);
    printf(" -> %d\n", Length(arr2, size));

    int arr3[] = {1, 1, 1, 1, 1, 1};
    printArray(arr3, size);
    printf(" -> %d\n", Length(arr3, size));

    return 0;
}

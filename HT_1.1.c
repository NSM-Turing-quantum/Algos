#include <stdio.h>

void reverseArray(int arr[], int left, int right)
{
    int temp;

    while (left < right)
    {
        temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;

        left++;
        right--;
    }
}

void sol_init(int arr[], int n, int k)
{
    if (arr == NULL || n <= 1)
        return;

    k = k % n;

    if (k < 0)
        k += n;

    if (k == 0)
        return;

    reverseArray(arr, 0, n - 1);
    reverseArray(arr, 0, k - 1);
    reverseArray(arr, k, n - 1);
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
    int arr1[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7;
    int k = 3;

    printf("Array: ");
    printArray(arr1, n);
    printf("k = %d\n", k);

    sol_init(arr1, n, k);

    printf("Reversed: ");
    printArray(arr1, n);
    printf("\n");

    int arr2[] = {1, 2, 3, 4, 5};

    n = 5;
    k = 15;

    printf("Array: ");
    printArray(arr2, n);
    printf("k = %d\n", k);

    sol_init(arr2, n, k);

    printf("Reversed: ");
    printArray(arr2, n);

    return 0;
}

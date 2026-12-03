#include <stdio.h>

void mergeArrays_2(int arr1[], int m, int arr2[], int n)
{
    int i = m - 1, j = n - 1, k = m + n - 1;

    if (arr1 == NULL || arr2 == NULL || m < 0 || n < 0)
        return;

    if (n == 0)
        return;

    while (i >= 0 && j >= 0)
    {
        if (arr1[i] > arr2[j])
        {
            arr1[k] = arr1[i];
            i--;
        }
        else
        {
            arr1[k] = arr2[j];
            j--;
        }
        k--;
    }

    while (j >= 0)
        arr1[k--] = arr2[j--];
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
    int a1[9] = {1, 2, 3, 7, 0, 0, 0, 0, 0};
    int n1 = 4;
    int a2[] = {2, 2, 5, 7, 8};
    int n2 = 5;

    printf("Array 1: ");
    printArray(a1, 9);
    printf("Array 2: ");
    printArray(a2, n2);

    mergeArrays_2(a1, n1, a2, n2);

    printf("Merged:  ");
    printArray(a1, n1 + n2);
    printf("\n");

    int a3[5] = {1, 2, 3, 0, 0};
    int n3 = 3;
    int a4[] = {4, 5};
    int n4 = 2;

    printf("Array 1: ");
    printArray(a3, 5);
    printf("Array 2: ");
    printArray(a4, n4);

    mergeArrays_2(a3, n3, a4, n4);

    printf("Merged:  ");
    printArray(a3, n3 + n4);

    return 0;
}

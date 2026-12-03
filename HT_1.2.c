#include <stdio.h>
#include <stdlib.h>

int *mergeArrays(int arr1[], int n1, int arr2[], int n2)
{
    if (arr1 == NULL || arr2 == NULL || n1 < 0 || n2 < 0)
        return NULL;

    if (n1 == 0 && n2 == 0)
        return NULL;

    int *result = (int *)malloc((n1 + n2) * sizeof(int));
    int i = 0, j = 0, k = 0;

    if (result == NULL)
        return NULL;

    while (i < n1 && j < n2)
    {
        if (arr1[i] <= arr2[j])
        {
            result[k++] = arr1[i++];
        }
        else
        {
            result[k++] = arr2[j++];
        }
    }

    while (i < n1)
        result[k++] = arr1[i++];

    while (j < n2)
        result[k++] = arr2[j++];

    return result;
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
    int a1[] = {1, 2, 3, 7};
    int n1 = 4;
    int a2[] = {2, 2, 5, 7, 8};
    int n2 = 5;

    printf("Array 1: ");
    printArray(a1, n1);
    printf("Array 2: ");
    printArray(a2, n2);

    int *merged1 = mergeArrays(a1, n1, a2, n2);
    printf("Merged:  ");
    printArray(merged1, n1 + n2);

    free(merged1);
    printf("\n");

    int a3[] = {};
    n1 = 0;
    int a4[] = {1, 2, 3};
    n2 = 3;

    printf("Array 1: ");
    printArray(a3, n1);
    printf("Array 2: ");
    printArray(a4, n2);

    int *merged2 = mergeArrays(a3, n1, a4, n2);
    printf("Merged:  ");
    printArray(merged2, n1 + n2);

    free(merged2);
    return 0;
}

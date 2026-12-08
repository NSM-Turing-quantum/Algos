#include <stdio.h>
#include <stdlib.h>

int MaxSubarray(int *arr, int n, int k)
{
    int *prefixSum;
    int i;
    int currentSum;
    int maxSum;

    if (n == 0 || k <= 0 || k > n)
    {
        return 0;
    }

    prefixSum = (int *)malloc((n + 1) * sizeof(int));
    if (prefixSum == NULL)
    {
        return 0;
    }

    prefixSum[0] = 0;
    for (i = 0; i < n; i++)
    {
        prefixSum[i + 1] = prefixSum[i] + arr[i];
    }

    maxSum = prefixSum[k] - prefixSum[0];

    for (i = 1; i <= n - k; i++)
    {
        currentSum = prefixSum[i + k] - prefixSum[i];
        if (currentSum > maxSum)
        {
            maxSum = currentSum;
        }
    }

    free(prefixSum);
    return maxSum;
}

int main(void)
{
    int arr1[] = {1, 4, 6, 8, 2, 35, 1, 0, 2};
    int k = 4, n = 9, result;

    result = MaxSubarray(arr1, n, k);
    printf("arr = [1, 4, 6, 8, 2, 35, 1, 0, 2], k = 4, max sum = %d\n", result);

    int arr2[] = {5, 3, 2, 1, 5};
    k = 2;
    n = 5;

    result = MaxSubarray(arr2, n, k);
    printf("\n\narr = [5, 3, 2, 1, 5], k = 2, max sum = %d\n", result);


    return 0;
}

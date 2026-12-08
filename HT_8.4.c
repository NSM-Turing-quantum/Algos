#include <stdio.h>

int Bin(int *arr, int n)
{
    int left;
    int right;
    int mid;

    if (n <= 0)
    {
        return -1;
    }

    left = 0;
    right = n - 1;

    while (left < right)
    {
        mid = left + (right - left) / 2;

        if (arr[mid] > arr[right])
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }

    return left;
}

int main(void)
{
    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {5, 6, 7, 0, 1, 2, 3};

    printf("[1, 2, 3, 4, 5]: %d\n", Bin(arr1, 5));
    printf("[5, 6, 7, 0, 1, 2, 3]: %d\n", Bin(arr2, 7));

    return 0;
}

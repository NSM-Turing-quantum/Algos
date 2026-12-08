#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *arr;
    int size;
    int capacity;
} MinHeap;

MinHeap *createMinHeap(int capacity)
{
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));

    heap->arr = (int *)malloc(capacity * sizeof(int));
    heap->size = 0;
    heap->capacity = capacity;

    return heap;
}

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void fix_heap(MinHeap *heap, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap->size && heap->arr[left] < heap->arr[smallest])
        smallest = left;

    if (right < heap->size && heap->arr[right] < heap->arr[smallest])
        smallest = right;

    if (smallest != i)
    {
        swap(&heap->arr[i], &heap->arr[smallest]);
        fix_heap(heap, smallest);
    }
}

int findK(int *nums, int size, int k)
{
    int i;
    int result;
    MinHeap *heap;

    if (k <= 0 || k > size)
        return -1;

    heap = createMinHeap(k);

    for (i = 0; i < k; i++)
    {
        heap->arr[i] = nums[i];
    }
    heap->size = k;

    for (i = k / 2 - 1; i >= 0; i--)
    {
        fix_heap(heap, i);
    }

    for (i = k; i < size; i++)
    {
        if (nums[i] > heap->arr[0])
        {
            heap->arr[0] = nums[i];
            fix_heap(heap, 0);
        }
    }

    result = heap->arr[0];

    free(heap->arr);
    free(heap);

    return result;
}

int main()
{
    int arr1[] = {3, 2, 1, 5, 6, 4};
    int size1 = 6;
    int k1 = 2;

    printf("Array: 3 2 1 5 6 4\n");
    printf("K = 2\n");
    printf("Result: %d\n", findK(arr1, size1, k1));


    int arr2[] = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    int size2 = 9;
    int k2 = 4;

    printf("\n\nArray: 3 2 3 1 2 4 5 5 6\n");
    printf("K = 4\n");
    printf("Result: %d\n", findK(arr2, size2, k2));


    return 0;
}

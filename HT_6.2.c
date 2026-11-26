#include <stdio.h>

int main()
{
    int n = 10, i, j;
    int Newton[n];

    Newton[0] = 1;
    for (i = 1; i < n; i++)
    {
        Newton[i] = 0;
    }

    for (i = 0; i < n; i++)
    {
        for (j = i; j >= 1; j--)
        {
            Newton[j] = Newton[j] + Newton[j - 1];
        }

        for (j = 0; j <= i; j++)
        {
            printf("%d ", Newton[j]);
        }
        printf("\n");
    }

    return 0;
}

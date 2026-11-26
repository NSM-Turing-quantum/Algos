#include <stdio.h>
#include <limits.h>

int coinChange(int *coins, int coinsSize, int amount)
{
    if (amount == 0)
    {
        return 0;
    }

    int dp[amount + 1];
    int i, j, cur_min;

    dp[0] = 0;

    for (i = 1; i <= amount; i++)
    {
        dp[i] = INT_MAX;
    }

    for (i = 1; i <= amount; i++)
    {
        for (j = 0; j < coinsSize; j++)
        {
            if (coins[j] <= i && dp[i - coins[j]] != INT_MAX)
            {
                cur_min = dp[i - coins[j]] + 1;

                if (cur_min < dp[i])
                {
                    dp[i] = cur_min;
                }
            }
        }
    }

    if (dp[amount] == INT_MAX)
    {
        return -1;
    }

    return dp[amount];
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
    int coins1[] = {1, 2, 5};
    printArray(coins1, 3);
    printf(" and amount 11 -> %d coins\n", coinChange(coins1, 3, 11));

    int coins2[] = {2};
    printArray(coins2, 1);
    printf(" and amount 3 -> %d coins\n", coinChange(coins2, 1, 3));

    return 0;
}

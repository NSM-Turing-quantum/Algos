#include <stdio.h>

int check(char *str)
{
    int sum;
    int i;

    sum = 0;
    i = 0;

    while (str[i] != '\0')
    {
        if (str[i] == '(')
        {
            sum = sum + 1;
        }
        else if (str[i] == ')')
        {
            sum = sum - 1;
        }

        if (sum < 0)
        {
            return 0;
        }

        i = i + 1;
    }

    if (sum == 0)
    {
        return 1;
    }

    return 0;
}

int main(void)
{
    char *test1 = "()";
    char *test2 = "(())(";


    printf("\"%s\" -> %d\n", test1, check(test1));
    printf("\"%s\" -> %d\n", test2, check(test2));


    return 0;
}

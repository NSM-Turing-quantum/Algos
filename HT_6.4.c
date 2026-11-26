#include <stdio.h>
#include <string.h>

int expand(char *s, int left, int right, int len)
{
    while (left >= 0 && right < len && s[left] == s[right])
    {
        left--;
        right++;
    }
    return right - left - 1;
}

void longPal(char *s, int len)
{
    if (len == 0)
    {
        printf("\n");
        return;
    }

    int start = 0, maxLength = 1;
    int i;
    int len1, len2, curLength;

    for (i = 0; i < len; i++)
    {
        len1 = expand(s, i, i, len);
        len2 = expand(s, i, i + 1, len);

        if (len1 > len2)
            curLength = len1;
        else
            curLength = len2;

        if (curLength > maxLength)
        {
            maxLength = curLength;
            start = i - (maxLength - 1) / 2;
        }
    }

    for (i = start; i < start + maxLength; i++)
    {
        printf("%c", s[i]);
    }
    printf("\n");
}

int main()
{
    char s1[] = "babad";
    printf("%s -> ", s1);
    longPal(s1, strlen(s1));

    char s2[] = "abbc";
    printf("%s -> ", s2);
    longPal(s2, strlen(s2));

    char s3[] = "abcd";
    printf("%s -> ", s3);
    longPal(s3, strlen(s3));

    char s4[] = "";
    printf("%s -> ", s4);
    longPal(s4, strlen(s4));

    char s5[] = "step on no pets";
    printf("%s -> ", s5);
    longPal(s5, strlen(s5));

    return 0;
}

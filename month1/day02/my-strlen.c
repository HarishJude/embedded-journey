#include <stdio.h>
#include <string.h>

int my_strlen(const char *s)
{
    int count = 0;

    while (s[count] != '\0')
    {
        count++;
    }
    return count;
}

int main(void)
{
    const char *tests[] = {"hello", "embedded", ""};

    for (int i = 0; i < 3; i++)
    {
        printf("mine: %d, real: %zu\n", my_strlen(tests[i]), strlen(tests[i]));
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof *p * 5);

    if (p == NULL)
    {
        return 1;
    };

    for (int i = 0; i < 5; i++)
    {
        p[i] = (i + 1) * (i + 1);
    };

    for (int i = 0; i < 5; i++)
    {
        printf("%d ", p[i]);
    };

    free(p);
    p = NULL;
}
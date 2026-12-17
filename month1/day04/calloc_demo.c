#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *p = malloc(sizeof *p * 5);

    for (int i = 0; i < 5; i++)
    {
        printf("%d ", p[i]);
    };

    printf("\n");

    int *j = calloc(5, sizeof *j);

    for (int i = 0; i < 5; i++)
    {
        printf("%d ", j[i]);
    };

    free(p);
    p = NULL;
    free(j);
    j = NULL;
}
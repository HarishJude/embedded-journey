#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    for (int i = 0; i < 5; i++)
    {
        char *p = malloc(100);
        if (p == NULL)
        {
            return 1;
        }
        p[0] = 'A';
        free(p);
        p == NULL;
    }
    printf("done\n");
    return 0;
}
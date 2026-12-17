#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int capacity = 2;
    int count = 0;
    int *p = malloc(capacity * sizeof *p);

    if (p == NULL)
    {
        return 1;
    };

    while (count <= capacity && count < 10)
    {
        for (int i = count; i < capacity && count < 10; i++)
        {
            p[i] = i + 1;
            count++;
        };

        printf("Capacity  = %d \n", capacity);
        if (count == capacity)
        {
            capacity *= 2;
            int *temp = realloc(p, capacity * sizeof *temp);

            if (temp == NULL)
            {
                free(p);
                return 1;
            };

            p = temp;
        };
    };

    printf("\n");
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", p[i]);
    };

    free(p);
    p = NULL;
};
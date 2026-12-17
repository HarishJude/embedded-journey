#include <stdio.h>
#include <stdlib.h>

int global_value = 100;

void show_global(void)
{
    printf("Global value = %d \n", global_value);
}

int main(void)
{
    show_global();

    int x = 10;
    {
        int x = 20;
        printf("X = %d \n", x);
    }
    printf("X = %d \n", x);

    int global_value = 5;
    printf("Global value = %d \n", global_value);
    show_global();

    for (int i = 0; i < 3; i++)
    {
        printf("%d ", i);
    }

    /// printf("%d ", i);
}
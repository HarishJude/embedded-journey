#include <stdio.h>

int main(void)
{
    int a[6] = {
        5, 10, 15, 20, 25, 30};

    // Using array notation

    printf("Result using array notation \n");
    printf(" \n");
    for (int i = 0; i < 6; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");

    // Using pointer notation

    int *d = a;

    printf("Result using array notation \n");
    printf(" \n");
    for (int i = 0; i < 6; i++)
    {
        printf("%d ", *(d + i));
    }
    printf("\n");

    // Using moving pointer

    printf("Result using array notation \n");
    printf(" \n");
    for (int i = 0; i < 6; i++)
    {
        printf("%d ", *(d++));
    }
    printf("\n");
}
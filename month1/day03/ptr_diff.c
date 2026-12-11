#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int a[6] = {
        5, 10, 15, 20, 25, 30};

    int *p1 = &a[1];
    int *p2 = &a[5];

    printf("%td \n", (p2 - p1));
    printf("%td\n", (char *)p2 - (char *)p1);
}
#include <stdio.h>

struct a
{
    char c1;
    int x;
    char c2;
};

struct b
{
    int x;
    char c1;
    char c2;
};

int main(void)
{
    printf("sizeof(struct a) = %zu\n", sizeof(struct a));
    printf("sizeof(struct b) = %zu\n", sizeof(struct b));
    return 0;
}

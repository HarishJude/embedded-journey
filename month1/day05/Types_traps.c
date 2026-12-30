#include <stdio.h>

int main(void)
{
    unsigned char c = 250;
    c += 10;
    printf("%u\n", (unsigned int)c); /* 4 (wraps mod 256) */

    printf("%d\n", -1 < 1u); /* 0 (signed -1 converts to huge unsigned) */

    int big = 300;
    unsigned char small = (unsigned char)big;
    printf("%u\n", (unsigned int)small); /* 44 (300 mod 256) */

    printf("%d\n", 010); /* 8 (leading 0 is octal) */

    return 0;
}

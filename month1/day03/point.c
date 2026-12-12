#include <stdio.h>

struct point
{
    int x;
    int y;
};

void print_point(struct point *p)
{
    printf("X = %d \n", p->x);
    printf("Y = %d \n", p->y);
}

void move_point(struct point *p, int dx, int dy)
{
    p->x = p->x + dx;
    p->y = p->y + dy;
}

int main(void)
{
    struct point pt = {.x = 3, .y = 4};
    // Initial value
    printf("Initial Values \n");
    printf(" \n");
    print_point(&pt);
    printf(" \n");

    // After addition
    printf("Final Values \n");
    printf(" \n");
    move_point(&pt, 2, -1);
    print_point(&pt);
}
#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swap_by_value(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
}

int main(void)
{
    int number1 = 15;
    int number2 = 30;

    printf("Initial:          number1 = %d, number2 = %d\n", number1, number2);
    printf("Addresses:        %p  %p\n", (void *)&number1, (void *)&number2);

    swap_by_value(number1, number2);
    printf("After by value:   number1 = %d, number2 = %d\n", number1, number2);

    swap(&number1, &number2);
    printf("After by pointer: number1 = %d, number2 = %d\n", number1, number2);

    return 0;
}
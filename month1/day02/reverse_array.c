#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void print_array(const int *arr, int length)
{
    for (int i = 0; i < length; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void)
{
    int array[8] = {34, 15, 17, 41, 11, 45, 65, 54};
    int length = sizeof(array) / sizeof(array[0]);

    printf("Before: ");
    print_array(array, length);

    int i = 0;
    int j = length - 1;
    while (i < j)
    {
        swap(&array[i], &array[j]);
        i++;
        j--;
    }

    printf("After:  ");
    print_array(array, length);
    return 0;
}
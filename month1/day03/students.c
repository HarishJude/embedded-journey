#include <stdio.h>

struct student
{
    char name[20];
    int id;
    float gpa;
};

struct student array[3] = {
    {"Asha", 1, 3.4f},
    {"Ravi", 2, 3.9f},
    {"Nila", 3, 3.1f}};

int best_student(const struct student *s, int n)
{
    int best_idx = 0;
    float best_gpa = s[0].gpa;

    for (int i = 0; i < n; i++)
    {
        if (s[i].gpa > best_gpa)
        {
            best_gpa = s[i].gpa;
            best_idx = i;
        }
    }
    return best_idx;
}

int main(void)
{
    int top_idx = best_student(array, 3);
    printf("Top student: %s (GPA: %.2f)\n", array[top_idx].name, array[top_idx].gpa);
    return 0;
}
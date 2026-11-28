#include <stdio.h>

struct student {
    int roll;
    char name[50];
    float marks;
};

struct student s[50];
int n;

void accept() {
    printf("Enter number of students: "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter roll, name, marks of student %d: ", i + 1);
        scanf("%d %s %f", &s[i].roll, s[i].name, &s[i].marks);
    }
}

void display() {
    printf("Roll\tName\tMarks\n");
    for (int i = 0; i < n; i++)
        printf("%d\t%s\t%.2f\n", s[i].roll, s[i].name, s[i].marks);
}

void selectionSort() {
    int i, j, p;
    struct student t;
    for (i = 0; i < n - 1; i++) {
        p = i;                         /* position of smallest */
        for (j = i + 1; j < n; j++)
            if (s[j].roll < s[p].roll) p = j;
        t = s[i]; s[i] = s[p]; s[p] = t;
    }
}

int main() {
    accept();
    printf("Before sorting:\n"); display();
    selectionSort();
    printf("After Selection Sort (by roll):\n"); display();
    return 0;
}

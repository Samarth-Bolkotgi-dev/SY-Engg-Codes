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

void shellSort() {
    int i, j, gap;
    struct student key;
    for (gap = n / 2; gap > 0; gap /= 2)
        for (i = gap; i < n; i++) {
            key = s[i];
            j = i;
            while (j >= gap && s[j - gap].roll > key.roll) {
                s[j] = s[j - gap];
                j -= gap;
            }
            s[j] = key;
        }
}

int main() {
    accept();
    printf("Before sorting:\n"); display();
    shellSort();
    printf("After Shell Sort (by roll):\n"); display();
    return 0;
}

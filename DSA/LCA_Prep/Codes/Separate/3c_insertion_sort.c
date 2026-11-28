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

void insertionSort() {
    int i, j;
    struct student key;
    for (i = 1; i < n; i++) {
        key = s[i];
        j = i - 1;
        while (j >= 0 && s[j].roll > key.roll) {
            s[j + 1] = s[j];           /* shift bigger one right */
            j--;
        }
        s[j + 1] = key;
    }
}

int main() {
    accept();
    printf("Before sorting:\n"); display();
    insertionSort();
    printf("After Insertion Sort (by roll):\n"); display();
    return 0;
}

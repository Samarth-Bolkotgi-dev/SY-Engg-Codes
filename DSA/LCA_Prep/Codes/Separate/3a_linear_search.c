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

int linearSearch(int key) {
    for (int i = 0; i < n; i++)
        if (s[i].roll == key) return i;
    return -1;
}

int main() {
    int key, p;
    accept();
    display();
    printf("Enter roll to search: "); scanf("%d", &key);
    p = linearSearch(key);
    if (p == -1) printf("Not found\n");
    else printf("Found at position %d: %s, %.2f\n", p + 1, s[p].name, s[p].marks);
    return 0;
}

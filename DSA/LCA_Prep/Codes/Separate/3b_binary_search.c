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

int binarySearch(int key) {            /* records must be sorted by roll */
    int l = 0, h = n - 1, m;
    while (l <= h) {
        m = (l + h) / 2;
        if (s[m].roll == key) return m;
        if (key < s[m].roll) h = m - 1;
        else l = m + 1;
    }
    return -1;
}

int main() {
    int key, p;
    printf("(Enter records in ascending order of roll)\n");
    accept();
    display();
    printf("Enter roll to search: "); scanf("%d", &key);
    p = binarySearch(key);
    if (p == -1) printf("Not found\n");
    else printf("Found at position %d: %s, %.2f\n", p + 1, s[p].name, s[p].marks);
    return 0;
}

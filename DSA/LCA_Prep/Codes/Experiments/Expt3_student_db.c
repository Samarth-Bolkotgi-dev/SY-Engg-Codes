#include <stdio.h>

struct student {
    int roll;
    char name[50];
    float marks;
};

struct student s[50];
int n = 0;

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

int binarySearch(int key) {            /* array must be sorted by roll */
    int l = 0, h = n - 1, m;
    while (l <= h) {
        m = (l + h) / 2;
        if (s[m].roll == key) return m;
        if (key < s[m].roll) h = m - 1;
        else l = m + 1;
    }
    return -1;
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

void showResult(int p) {
    if (p == -1) printf("Not found\n");
    else printf("Found at position %d: %s, %.2f\n", p + 1, s[p].name, s[p].marks);
}

int main() {
    int ch, key;
    do {
        printf("\n1.Accept 2.Display 3.Linear Search 4.Binary Search\n");
        printf("5.Insertion Sort 6.Selection Sort 7.Shell Sort 8.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: accept(); break;
        case 2: display(); break;
        case 3: printf("Enter roll: "); scanf("%d", &key); showResult(linearSearch(key)); break;
        case 4: insertionSort();       /* binary search needs sorted data */
                printf("Enter roll: "); scanf("%d", &key); showResult(binarySearch(key)); break;
        case 5: insertionSort(); printf("Sorted by roll (Insertion)\n"); display(); break;
        case 6: selectionSort(); printf("Sorted by roll (Selection)\n"); display(); break;
        case 7: shellSort();     printf("Sorted by roll (Shell)\n");     display(); break;
        case 8: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 8);
    return 0;
}

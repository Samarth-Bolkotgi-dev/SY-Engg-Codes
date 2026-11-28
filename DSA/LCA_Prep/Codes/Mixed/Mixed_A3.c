#include <stdio.h>
#include <stdlib.h>

typedef struct student {
    int regno;
    char name[50];
    float marks;
    struct student *next;
} student;

void sortedInsert(student *head) {          /* insertion-sort idea: put node at right place */
    student *curr = (student *)malloc(sizeof(student)), *p = head;
    printf("Enter RegNo, Name, Marks: ");
    scanf("%d %s %f", &curr->regno, curr->name, &curr->marks);
    while (p->next != NULL && p->next->regno < curr->regno)
        p = p->next;
    curr->next = p->next;
    p->next = curr;
}
void display(student *head) {
    printf("RegNo\tName\tMarks\n");
    for (student *p = head->next; p != NULL; p = p->next)
        printf("%d\t%s\t%.1f\n", p->regno, p->name, p->marks);
}
student *linearSearch(student *head, int key) {
    for (student *p = head->next; p != NULL; p = p->next)
        if (p->regno == key) return p;
    return NULL;
}
void topper(student *head) {                /* selection idea: find max */
    student *best = head->next;
    for (student *p = head->next; p != NULL; p = p->next)
        if (p->marks > best->marks) best = p;
    if (best) printf("Topper: %s (%.1f)\n", best->name, best->marks);
}
int main() {
    student *head = (student *)malloc(sizeof(student)), *f;
    int n, key;
    head->next = NULL;
    printf("How many students? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) sortedInsert(head);
    printf("List (always sorted by RegNo):\n"); display(head);
    printf("Enter RegNo to search: "); scanf("%d", &key);
    f = linearSearch(head, key);
    if (f) printf("Found: %s, %.1f\n", f->name, f->marks);
    else printf("Not found\n");
    topper(head);
    return 0;
}

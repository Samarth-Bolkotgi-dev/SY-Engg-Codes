#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct student {
    int regno;
    char name[50];
    struct student *next;
} student;

/* head is a dummy header node: real data starts at head->next */

void add(student *head) {
    student *curr, *temp = head;
    curr = (student *)malloc(sizeof(student));
    printf("Enter RegNo and Name: ");
    scanf("%d %s", &curr->regno, curr->name);
    curr->next = NULL;
    while (temp->next != NULL)           /* go to last node */
        temp = temp->next;
    temp->next = curr;
}

void display(student *head) {
    student *p = head->next;
    if (p == NULL) { printf("List is empty.\n"); return; }
    printf("RegNo\tName\n");
    while (p != NULL) {
        printf("%d\t%s\n", p->regno, p->name);
        p = p->next;
    }
}

void sort(student *head) {               /* bubble sort on RegNo, swap the data */
    student *i, *j;
    int tr;
    char tn[50];
    if (head->next == NULL) return;
    for (i = head->next; i->next != NULL; i = i->next)
        for (j = head->next; j->next != NULL; j = j->next)
            if (j->regno > j->next->regno) {
                tr = j->regno; j->regno = j->next->regno; j->next->regno = tr;
                strcpy(tn, j->name); strcpy(j->name, j->next->name); strcpy(j->next->name, tn);
            }
}

int main() {
    int n;
    student *head = (student *)malloc(sizeof(student));
    head->next = NULL;
    printf("How many students? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) add(head);
    printf("Before sorting:\n"); display(head);
    sort(head);
    printf("After sorting by RegNo:\n"); display(head);
    return 0;
}

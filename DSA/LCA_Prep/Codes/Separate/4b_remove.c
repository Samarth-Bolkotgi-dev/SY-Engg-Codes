#include <stdio.h>
#include <stdlib.h>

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

void removeStudent(student *head, int reg) {
    student *prev = head, *curr = head->next;
    while (curr != NULL && curr->regno != reg) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) { printf("RegNo %d not found.\n", reg); return; }
    prev->next = curr->next;             /* bypass the node */
    free(curr);
    printf("RegNo %d removed.\n", reg);
}

int main() {
    int reg;
    int n;
    student *head = (student *)malloc(sizeof(student));
    head->next = NULL;
    printf("How many students? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) add(head);
    display(head);
    printf("Enter RegNo to remove: "); scanf("%d", &reg);
    removeStudent(head, reg);
    display(head);
    return 0;
}

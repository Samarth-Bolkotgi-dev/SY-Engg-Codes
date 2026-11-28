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

void reverse(student *head) {            /* three-pointer method */
    student *prev = NULL, *curr = head->next, *nxt;
    while (curr != NULL) {
        nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    head->next = prev;
}

int main() {
    int n;
    student *head = (student *)malloc(sizeof(student));
    head->next = NULL;
    printf("How many students? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) add(head);
    printf("Original list:\n"); display(head);
    reverse(head);
    printf("Reversed list:\n"); display(head);
    return 0;
}

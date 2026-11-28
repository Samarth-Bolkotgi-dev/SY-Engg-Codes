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
    printf("Student added.\n");
}

void removeStudent(student *head) {
    int reg;
    student *prev = head, *curr = head->next;
    printf("Enter RegNo to remove: "); scanf("%d", &reg);
    while (curr != NULL && curr->regno != reg) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) { printf("RegNo %d not found.\n", reg); return; }
    prev->next = curr->next;             /* bypass the node */
    free(curr);
    printf("Student removed.\n");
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

int count(student *head) {
    int n = 0;
    student *p = head->next;
    while (p != NULL) { n++; p = p->next; }
    return n;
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
    printf("List sorted by RegNo.\n");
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
    printf("List reversed.\n");
}

int main() {
    int ch;
    student *head = (student *)malloc(sizeof(student));
    head->next = NULL;
    do {
        printf("\n1.Add 2.Remove 3.Display 4.Count 5.Sort 6.Reverse 7.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: add(head); break;
        case 2: removeStudent(head); break;
        case 3: display(head); break;
        case 4: printf("Total participants = %d\n", count(head)); break;
        case 5: sort(head); break;
        case 6: reverse(head); break;
        case 7: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 7);
    return 0;
}

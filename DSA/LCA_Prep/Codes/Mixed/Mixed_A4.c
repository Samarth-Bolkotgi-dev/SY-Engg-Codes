#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} node;

node *top = NULL;                           /* top of stack = head of list */

void push(int x) {                          /* insert at beginning */
    node *t = (node *)malloc(sizeof(node));
    t->data = x;
    t->next = top;
    top = t;
    printf("%d pushed\n", x);
}
void pop() {                                /* delete from beginning */
    if (top == NULL) { printf("Stack underflow\n"); return; }
    node *t = top;
    printf("%d popped\n", t->data);
    top = top->next;
    free(t);
}
void peek() {
    if (top == NULL) printf("Stack empty\n");
    else printf("Top = %d\n", top->data);
}
void display() {
    if (top == NULL) { printf("Stack empty\n"); return; }
    printf("Stack (top to bottom): ");
    for (node *p = top; p != NULL; p = p->next) printf("%d ", p->data);
    printf("\n");
}
int main() {
    int ch, x;
    do {
        printf("\n1.Push 2.Pop 3.Peek 4.Display 5.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter value: "); scanf("%d", &x); push(x); break;
        case 2: pop(); break;
        case 3: peek(); break;
        case 4: display(); break;
        }
    } while (ch != 5);
    return 0;
}

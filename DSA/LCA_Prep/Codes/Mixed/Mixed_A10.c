#include <stdio.h>
#include <stdlib.h>

typedef struct node { int data; struct node *next; } node;

node *rear = NULL;                          /* only rear; front is rear->next */

void enqueue(int x) {
    node *t = malloc(sizeof(node));
    t->data = x;
    if (rear == NULL) t->next = t;          /* single node points to itself */
    else { t->next = rear->next; rear->next = t; }
    rear = t;
    printf("%d enqueued\n", x);
}
void dequeue() {
    if (rear == NULL) { printf("Queue empty\n"); return; }
    node *f = rear->next;                   /* front node */
    printf("%d dequeued\n", f->data);
    if (f == rear) rear = NULL;             /* was the only node */
    else rear->next = f->next;
    free(f);
}
void display() {
    if (rear == NULL) { printf("Queue empty\n"); return; }
    node *p = rear->next;
    printf("Queue: ");
    do { printf("%d ", p->data); p = p->next; } while (p != rear->next);
    printf("\n");
}
int main() {
    int ch, x;
    do {
        printf("\n1.Enqueue 2.Dequeue 3.Display 4.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter value: "); scanf("%d", &x); enqueue(x); break;
        case 2: dequeue(); break;
        case 3: display(); break;
        }
    } while (ch != 4);
    return 0;
}

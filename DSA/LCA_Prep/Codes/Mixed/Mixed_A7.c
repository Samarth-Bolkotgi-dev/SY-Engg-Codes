#include <stdio.h>
#define SIZE 5

int q[SIZE], front = -1, rear = -1;         /* circular queue */
int st[SIZE], top = -1;                     /* stack          */

void enqueue(int x) {
    if ((rear + 1) % SIZE == front) { printf("Queue full\n"); return; }
    if (front == -1) front = 0;
    rear = (rear + 1) % SIZE;
    q[rear] = x;
}
int dequeue() {
    int x = q[front];
    if (front == rear) front = rear = -1;
    else front = (front + 1) % SIZE;
    return x;
}
void push(int x) { st[++top] = x; }
int  pop()       { return st[top--]; }

void display() {
    if (front == -1) { printf("Empty\n"); return; }
    for (int i = front; ; i = (i + 1) % SIZE) {
        printf("%d ", q[i]);
        if (i == rear) break;
    }
    printf("\n");
}
void reverseQueue() {
    while (front != -1) push(dequeue());    /* queue -> stack */
    while (top != -1) enqueue(pop());       /* stack -> queue (now reversed) */
}
int main() {
    int n, x;
    printf("How many elements (max %d)? ", SIZE); scanf("%d", &n);
    printf("Enter elements: ");
    for (int i = 0; i < n; i++) { scanf("%d", &x); enqueue(x); }
    printf("Queue          : "); display();
    reverseQueue();
    printf("Reversed queue : "); display();
    return 0;
}

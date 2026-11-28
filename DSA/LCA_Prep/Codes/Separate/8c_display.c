#include <stdio.h>
#include <string.h>

#define SIZE 5

struct job {
    int id;
    char title[50];
};

struct job q[SIZE];
int front = -1, rear = -1;

int isEmpty() { return front == -1; }
int isFull()  { return (rear + 1) % SIZE == front; }

void enqueue(int id, char title[]) {
    if (isFull()) { printf("Queue is Full! Cannot add Job %d\n", id); return; }
    if (front == -1) front = 0;          /* first job */
    rear = (rear + 1) % SIZE;            /* wrap around */
    q[rear].id = id;
    strcpy(q[rear].title, title);
    printf("Job %d (%s) added.\n", id, title);
}

void dequeue() {
    if (isEmpty()) return;
    if (front == rear) front = rear = -1;
    else front = (front + 1) % SIZE;
}

void display() {
    if (isEmpty()) { printf("No pending print jobs.\n"); return; }
    printf("Pending Jobs:\nJobID\tTitle\n");
    int i = front;
    while (1) {
        printf("%d\t%s\n", q[i].id, q[i].title);
        if (i == rear) break;
        i = (i + 1) % SIZE;
    }
}

int main() {
    int n, id;
    char title[50];
    printf("How many jobs? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter Job ID and Title: "); scanf("%d %[^\n]", &id, title);
        enqueue(id, title);
    }
    dequeue(); dequeue();                    /* 2 jobs printed, slots 0 and 1 freed */
    printf("2 jobs printed. Add 2 more jobs:\n");
    for (int i = 0; i < 2; i++) {
        printf("Enter Job ID and Title: "); scanf("%d %[^\n]", &id, title);
        enqueue(id, title);                  /* rear wraps to slots 0, 1 */
    }
    display();                               /* walks front ... SIZE-1, 0 ... rear */
    printf("front = %d, rear = %d\n", front, rear);
    return 0;
}

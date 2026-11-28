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
    if (isEmpty()) { printf("Queue is Empty! No jobs to process.\n"); return; }
    printf("Processing Job %d (%s)\n", q[front].id, q[front].title);
    if (front == rear) front = rear = -1;    /* last job -> queue empty */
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
    int k;
    int n, id;
    char title[50];
    printf("How many jobs? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter Job ID and Title: "); scanf("%d %[^\n]", &id, title);
        enqueue(id, title);
    }
    display();
    printf("How many jobs to process? "); scanf("%d", &k);
    for (int i = 0; i < k; i++) dequeue();
    display();
    return 0;
}

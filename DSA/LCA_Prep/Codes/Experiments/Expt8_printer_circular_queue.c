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
    int ch, id;
    char title[50];
    do {
        printf("\n1.Add Job 2.Process Job 3.Display 4.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1:
            printf("Enter Job ID: "); scanf("%d", &id);
            printf("Enter Document Title: "); scanf(" %[^\n]", title);
            enqueue(id, title);
            break;
        case 2: dequeue(); break;
        case 3: display(); break;
        case 4: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 4);
    return 0;
}

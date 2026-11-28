#include <stdio.h>
#include <string.h>

#define SIZE 5

int jobIDs[SIZE];
char titles[SIZE][50];
int front = -1, rear = -1;

void enqueue(int id, char title[]) {
    if ((rear + 1) % SIZE == front) {
        printf("Queue is Full! Cannot add Job ID %d\n", id);
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % SIZE;
    jobIDs[rear] = id;
    strcpy(titles[rear], title);
    printf("Job ID %d (%s) added to queue.\n", id, title);
}

void dequeue() {
    if (front == -1) {
        printf("Queue is Empty! No jobs to process.\n");
        return;
    }

    printf("Processing Job ID %d (%s)\n", jobIDs[front], titles[front]);

    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % SIZE;
    }
}

void display() {
    if (front == -1) {
        printf("No pending print jobs.\n");
        return;
    }

    printf("Pending Print Jobs:\n");
    int i = front;
    while (1) {
        printf("Job ID: %d, Title: %s\n", jobIDs[i], titles[i]);
        if (i == rear)
            break;
        i = (i + 1) % SIZE;
    }
}

int main() {
    int choice, id;
    char title[50];

    while (1) {
        printf("\nPrinter Queue Manager\n");
        printf("1. Add Print Job\n");
        printf("2. Process Print Job\n");
        printf("3. Display Pending Jobs\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Job ID: ");
                scanf("%d", &id);
                printf("Enter Document Title: ");
                scanf(" %[^\n]", title);
                enqueue(id, title);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
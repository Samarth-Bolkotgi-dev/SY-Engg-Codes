#include <stdio.h>
#include <string.h>
#define SIZE 5

struct job { int id; char title[50]; };
struct job q[SIZE];
int front = -1, rear = -1;

void enqueue(int id, char title[]) {
    if ((rear + 1) % SIZE == front) { printf("Queue full\n"); return; }
    if (front == -1) front = 0;
    rear = (rear + 1) % SIZE;
    q[rear].id = id; strcpy(q[rear].title, title);
}
void dequeue() {
    if (front == -1) { printf("Queue empty\n"); return; }
    printf("Processing Job %d (%s)\n", q[front].id, q[front].title);
    if (front == rear) front = rear = -1;
    else front = (front + 1) % SIZE;
}
int count() {                               /* number of jobs in queue */
    if (front == -1) return 0;
    return (rear - front + SIZE) % SIZE + 1;
}
void searchJob(int key) {                   /* linear search, walking circularly */
    for (int k = 0, i = front; k < count(); k++, i = (i + 1) % SIZE)
        if (q[i].id == key) { printf("Job %d found: %s, %d job(s) ahead of it\n", key, q[i].title, k); return; }
    printf("Job %d not in queue\n", key);
}
void displaySorted() {                      /* copy to array, insertion sort; queue untouched */
    struct job a[SIZE], key;
    int n = count(), j;
    for (int k = 0, i = front; k < n; k++, i = (i + 1) % SIZE) a[k] = q[i];
    for (int i = 1; i < n; i++) {
        key = a[i]; j = i - 1;
        while (j >= 0 && a[j].id > key.id) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
    printf("Pending jobs sorted by ID:\n");
    for (int i = 0; i < n; i++) printf("%d\t%s\n", a[i].id, a[i].title);
}
int main() {
    int ch, id;
    char t[50];
    do {
        printf("\n1.Add 2.Process 3.Search Job 4.Display Sorted 5.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter Job ID and Title: "); scanf("%d %s", &id, t); enqueue(id, t); break;
        case 2: dequeue(); break;
        case 3: printf("Enter Job ID: "); scanf("%d", &id); searchJob(id); break;
        case 4: displaySorted(); break;
        }
    } while (ch != 5);
    return 0;
}

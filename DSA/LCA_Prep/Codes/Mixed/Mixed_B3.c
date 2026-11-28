#include <stdio.h>
#include <string.h>
#define SIZE 5

struct job { int id; char title[50]; };

struct job q[SIZE];  int front = -1, rear = -1;      /* pending jobs (circular queue) */
struct job hist[50]; int top = -1;                   /* printed jobs (stack)          */

void enqueue(struct job j) {
    if ((rear + 1) % SIZE == front) { printf("Queue full\n"); return; }
    if (front == -1) front = 0;
    rear = (rear + 1) % SIZE;
    q[rear] = j;
    printf("Job %d queued\n", j.id);
}
void processJob() {
    if (front == -1) { printf("No pending jobs\n"); return; }
    struct job j = q[front];
    if (front == rear) front = rear = -1; else front = (front + 1) % SIZE;
    printf("Printed Job %d (%s)\n", j.id, j.title);
    hist[++top] = j;                                 /* push to history */
}
void reprintLast() {
    if (top == -1) { printf("History empty\n"); return; }
    struct job j = hist[top--];                      /* pop latest printed */
    printf("Re-queuing Job %d for reprint\n", j.id);
    enqueue(j);
}
void showAll() {
    printf("Pending : ");
    if (front != -1) for (int i = front; ; i = (i + 1) % SIZE) { printf("%d ", q[i].id); if (i == rear) break; }
    printf("\nHistory (latest first): ");
    for (int i = top; i >= 0; i--) printf("%d ", hist[i].id);
    printf("\n");
}
void searchHistory(int key) {                        /* linear search */
    for (int i = top; i >= 0; i--)
        if (hist[i].id == key) { printf("Job %d (%s) was printed\n", key, hist[i].title); return; }
    printf("Job %d not printed yet\n", key);
}
int main() {
    int ch, id; struct job j;
    do {
        printf("\n1.Add 2.Print 3.Reprint Last 4.Show 5.Search History 6.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter Job ID and Title: "); scanf("%d %s", &j.id, j.title); enqueue(j); break;
        case 2: processJob(); break;
        case 3: reprintLast(); break;
        case 4: showAll(); break;
        case 5: printf("Enter Job ID: "); scanf("%d", &id); searchHistory(id); break;
        }
    } while (ch != 6);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct job {
    int id;
    char title[50];
    struct job *next;
} job;

job *front = NULL, *rear = NULL;            /* insert at rear, delete from front */

void enqueue(int id, char title[]) {
    job *t = (job *)malloc(sizeof(job));
    t->id = id; strcpy(t->title, title); t->next = NULL;
    if (rear == NULL) front = rear = t;     /* first job */
    else { rear->next = t; rear = t; }
    printf("Job %d added.\n", id);
}
void dequeue() {
    if (front == NULL) { printf("No jobs to process.\n"); return; }
    job *t = front;
    printf("Processing Job %d (%s)\n", t->id, t->title);
    front = front->next;
    if (front == NULL) rear = NULL;         /* queue became empty */
    free(t);
}
void display() {
    if (front == NULL) { printf("No pending jobs.\n"); return; }
    printf("JobID\tTitle\n");
    for (job *p = front; p != NULL; p = p->next) printf("%d\t%s\n", p->id, p->title);
}
int main() {
    int ch, id;
    char title[50];
    do {
        printf("\n1.Add Job 2.Process Job 3.Display 4.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter Job ID and Title: "); scanf("%d %s", &id, title); enqueue(id, title); break;
        case 2: dequeue(); break;
        case 3: display(); break;
        }
    } while (ch != 4);
    return 0;
}

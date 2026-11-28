#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEATS 3
#define SIZE 5

typedef struct student { int regno; char name[30]; struct student *next; } student;
struct waiting { int regno; char name[30]; };

student *head;                               /* enrolled list (header node) */
struct waiting wq[SIZE];                     /* circular waitlist queue     */
int front = -1, rear = -1;

/* ---------- linked list (Expt 4) ---------- */
int count() { int n = 0; for (student *p = head->next; p; p = p->next) n++; return n; }

void addToList(int r, char nm[]) {
    student *t = malloc(sizeof(student)), *p = head;
    t->regno = r; strcpy(t->name, nm); t->next = NULL;
    while (p->next != NULL) p = p->next;
    p->next = t;
    printf("%d %s ENROLLED\n", r, nm);
}
int removeFromList(int r) {
    student *prev = head, *curr = head->next;
    while (curr && curr->regno != r) { prev = curr; curr = curr->next; }
    if (!curr) return 0;
    prev->next = curr->next; free(curr);
    return 1;
}
void displayList() {
    printf("Enrolled (%d/%d):\n", count(), SEATS);
    for (student *p = head->next; p; p = p->next) printf("  %d\t%s\n", p->regno, p->name);
}
/* ---------- circular queue (Expt 8) ---------- */
void enqueue(int r, char nm[]) {
    if ((rear + 1) % SIZE == front) { printf("Waitlist full\n"); return; }
    if (front == -1) front = 0;
    rear = (rear + 1) % SIZE;
    wq[rear].regno = r; strcpy(wq[rear].name, nm);
    printf("%d %s added to WAITLIST\n", r, nm);
}
struct waiting dequeue() {
    struct waiting w = wq[front];
    if (front == rear) front = rear = -1; else front = (front + 1) % SIZE;
    return w;
}
void displayWait() {
    printf("Waitlist: ");
    if (front == -1) { printf("empty\n"); return; }
    for (int i = front; ; i = (i + 1) % SIZE) { printf("%d(%s) ", wq[i].regno, wq[i].name); if (i == rear) break; }
    printf("\n");
}
/* ---------- search & sort on array (Expt 3) ---------- */
void searchEnrolled(int key) {
    student a[SEATS], t; int n = 0, i, j, gap, l, h, m;
    for (student *p = head->next; p; p = p->next) a[n++] = *p;          /* list -> array */
    for (gap = n / 2; gap > 0; gap /= 2)                                 /* shell sort    */
        for (i = gap; i < n; i++) {
            t = a[i];
            for (j = i; j >= gap && a[j - gap].regno > t.regno; j -= gap) a[j] = a[j - gap];
            a[j] = t;
        }
    l = 0; h = n - 1;                                                     /* binary search */
    while (l <= h) {
        m = (l + h) / 2;
        if (a[m].regno == key) { printf("%d is enrolled: %s\n", key, a[m].name); return; }
        if (key < a[m].regno) h = m - 1; else l = m + 1;
    }
    printf("%d is not enrolled\n", key);
}
/* ---------- glue ---------- */
void registerStudent() {
    int r; char nm[30];
    printf("Enter RegNo and Name: "); scanf("%d %s", &r, nm);
    if (count() < SEATS) addToList(r, nm);
    else enqueue(r, nm);
}
void cancel() {
    int r;
    printf("Enter RegNo to cancel: "); scanf("%d", &r);
    if (!removeFromList(r)) { printf("Not enrolled\n"); return; }
    printf("%d cancelled\n", r);
    if (front != -1) { struct waiting w = dequeue(); addToList(w.regno, w.name); }  /* seat freed */
}
int main() {
    int ch, key;
    head = malloc(sizeof(student)); head->next = NULL;
    do {
        printf("\n1.Register 2.Cancel 3.Display 4.Search 5.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: registerStudent(); break;
        case 2: cancel(); break;
        case 3: displayList(); displayWait(); break;
        case 4: printf("Enter RegNo: "); scanf("%d", &key); searchEnrolled(key); break;
        }
    } while (ch != 5);
    return 0;
}

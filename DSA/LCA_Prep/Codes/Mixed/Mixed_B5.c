#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct poly { int coeff, exp; struct poly *next; } poly;

poly *newList() { poly *h = malloc(sizeof(poly)); h->next = h; return h; }

void insertSorted(poly *head, int c, int e) {        /* decreasing exp, combine like terms */
    poly *p = head;
    while (p->next != head && p->next->exp > e) p = p->next;
    if (p->next != head && p->next->exp == e) { p->next->coeff += c; return; }
    poly *t = malloc(sizeof(poly));
    t->coeff = c; t->exp = e; t->next = p->next; p->next = t;
}
void create(poly *head) {
    int n, c, e;
    printf("Enter number of terms: "); scanf("%d", &n);
    for (int i = 0; i < n; i++) { printf("coeff exp: "); scanf("%d %d", &c, &e); insertSorted(head, c, e); }
}
void display(poly *head) {
    int first = 1;
    for (poly *p = head->next; p != head; p = p->next) {
        if (p->coeff == 0) continue;
        if (!first) printf(" + ");
        printf("%dx^%d", p->coeff, p->exp); first = 0;
    }
    if (first) printf("0");
    printf("\n");
}
void add(poly *p1, poly *p2, poly *s) {
    for (poly *p = p1->next; p != p1; p = p->next) insertSorted(s, p->coeff, p->exp);
    for (poly *p = p2->next; p != p2; p = p->next) insertSorted(s, p->coeff, p->exp);
}
long evaluate(poly *head, int x) {
    long v = 0;
    for (poly *p = head->next; p != head; p = p->next) v += p->coeff * (long)pow(x, p->exp);
    return v;
}
void displayAscending(poly *head) {                  /* stack reverses the order */
    poly *st[50]; int top = -1;
    for (poly *p = head->next; p != head; p = p->next) if (p->coeff) st[++top] = p;
    while (top >= 0) {
        poly *p = st[top--];
        printf("%dx^%d", p->coeff, p->exp);
        if (top >= 0) printf(" + ");
    }
    printf("\n");
}
int main() {
    poly *p1 = newList(), *p2 = newList(), *s = newList();
    int x;
    printf("P1 (terms in any order)\n"); create(p1);
    printf("P2 (terms in any order)\n"); create(p2);
    add(p1, p2, s);
    printf("Sum (descending) = "); display(s);
    printf("Sum (ascending)  = "); displayAscending(s);
    printf("Enter x: "); scanf("%d", &x);
    printf("Sum at x=%d is %ld\n", x, evaluate(s, x));
    return 0;
}

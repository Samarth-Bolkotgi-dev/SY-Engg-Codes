#include <stdio.h>
#include <stdlib.h>

typedef struct poly { int coeff, exp; struct poly *next; } poly;

poly *newList() { poly *h = malloc(sizeof(poly)); h->next = h; return h; }

void insertSorted(poly *head, int c, int e) {   /* keep exponents in decreasing order */
    poly *p = head;
    while (p->next != head && p->next->exp > e) p = p->next;
    if (p->next != head && p->next->exp == e) {  /* like term: just add coefficient */
        p->next->coeff += c;
        return;
    }
    poly *t = malloc(sizeof(poly));
    t->coeff = c; t->exp = e;
    t->next = p->next;
    p->next = t;
}
void create(poly *head) {
    int n, c, e;
    printf("Enter number of terms: "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter coeff and exp (any order): "); scanf("%d %d", &c, &e);
        insertSorted(head, c, e);
    }
}
void display(poly *head) {
    int first = 1;
    for (poly *p = head->next; p != head; p = p->next) {
        if (p->coeff == 0) continue;            /* 5x^3 + -5x^3 cancels out */
        if (!first) printf(" + ");
        printf("%dx^%d", p->coeff, p->exp);
        first = 0;
    }
    if (first) printf("0");
    printf("\n");
}
void add(poly *p1, poly *p2, poly *sum) {       /* simplest: insert every term into sum */
    for (poly *p = p1->next; p != p1; p = p->next) insertSorted(sum, p->coeff, p->exp);
    for (poly *p = p2->next; p != p2; p = p->next) insertSorted(sum, p->coeff, p->exp);
}
int main() {
    poly *p1 = newList(), *p2 = newList(), *s = newList();
    printf("First polynomial\n");  create(p1);
    printf("Second polynomial\n"); create(p2);
    printf("P1  = "); display(p1);
    printf("P2  = "); display(p2);
    add(p1, p2, s);
    printf("Sum = "); display(s);
    return 0;
}

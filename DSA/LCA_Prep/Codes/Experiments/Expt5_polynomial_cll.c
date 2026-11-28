#include <stdio.h>
#include <stdlib.h>

typedef struct poly {
    int coeff, exp;
    struct poly *next;
} poly;

/* each polynomial has a header node; last node points back to the header (circular) */

poly *newList() {
    poly *h = (poly *)malloc(sizeof(poly));
    h->next = h;                         /* empty circular list */
    return h;
}

void append(poly **tail, poly *head, int coeff, int exp) {
    poly *curr = (poly *)malloc(sizeof(poly));
    curr->coeff = coeff;
    curr->exp = exp;
    curr->next = head;                   /* new last node points to header */
    (*tail)->next = curr;
    *tail = curr;
}

void create(poly *head) {
    int n, coeff, exp;
    poly *tail = head;
    printf("Enter number of terms: "); scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter coeff and exp (decreasing exp): ");
        scanf("%d %d", &coeff, &exp);
        append(&tail, head, coeff, exp);
    }
}

void display(poly *head) {
    poly *p = head->next;
    if (p == head) { printf("0\n"); return; }
    while (p != head) {                  /* stop when we come back to header */
        printf("%dx^%d", p->coeff, p->exp);
        if (p->next != head) printf(" + ");
        p = p->next;
    }
    printf("\n");
}

void add(poly *p1, poly *p2, poly *sum) {
    poly *a = p1->next, *b = p2->next, *tail = sum;
    while (a != p1 && b != p2) {
        if (a->exp == b->exp) {
            if (a->coeff + b->coeff != 0)
                append(&tail, sum, a->coeff + b->coeff, a->exp);
            a = a->next; b = b->next;
        } else if (a->exp > b->exp) {
            append(&tail, sum, a->coeff, a->exp); a = a->next;
        } else {
            append(&tail, sum, b->coeff, b->exp); b = b->next;
        }
    }
    while (a != p1) { append(&tail, sum, a->coeff, a->exp); a = a->next; }
    while (b != p2) { append(&tail, sum, b->coeff, b->exp); b = b->next; }
}

int main() {
    poly *p1 = newList(), *p2 = newList(), *sum = newList();
    printf("First polynomial\n");  create(p1);
    printf("Second polynomial\n"); create(p2);
    printf("P1  = "); display(p1);
    printf("P2  = "); display(p2);
    add(p1, p2, sum);
    printf("Sum = "); display(sum);
    return 0;
}

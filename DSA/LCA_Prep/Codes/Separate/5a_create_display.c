#include <stdio.h>
#include <stdlib.h>

typedef struct poly {
    int coeff, exp;
    struct poly *next;
} poly;

/* header node; last term points back to the header (circular) */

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

int main() {
    poly *p = newList();
    create(p);
    printf("Polynomial = "); display(p);
    return 0;
}

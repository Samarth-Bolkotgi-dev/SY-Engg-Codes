#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

typedef struct node { int data; struct node *next; } node;
node *top = NULL;                           /* ONE linked-list stack used for both jobs */

void push(int x) { node *t = malloc(sizeof(node)); t->data = x; t->next = top; top = t; }
int  pop() {
    if (top == NULL) return '\0';
    node *t = top; int x = t->data; top = top->next; free(t); return x;
}
int  peek()    { return top == NULL ? '\0' : top->data; }
int  isEmpty() { return top == NULL; }

int getICP(char op) {
    if (op == '(' || op == '^') return 4;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return -1;
}
int getISP(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    if (op == '(') return 0;
    return -1;
}
void infixToPostfix(char in[], char post[]) {
    int j = 0; char x;
    for (int i = 0; in[i] != '\0'; i++) {
        char c = in[i];
        if (isalnum(c)) post[j++] = c;
        else if (c == ')') { while ((x = pop()) != '(' && x != '\0') post[j++] = x; }
        else {
            while (!isEmpty() && getISP(peek()) >= getICP(c)) post[j++] = pop();
            push(c);
        }
    }
    while (!isEmpty()) post[j++] = pop();
    post[j] = '\0';
}
int evaluate(char post[]) {
    int a, b;
    for (int i = 0; post[i] != '\0'; i++) {
        char c = post[i];
        if (isdigit(c)) push(c - '0');
        else {
            b = pop(); a = pop();
            switch (c) {
            case '+': push(a + b); break;
            case '-': push(a - b); break;
            case '*': push(a * b); break;
            case '/': push(a / b); break;
            case '^': push((int)pow(a, b)); break;
            }
        }
    }
    return pop();
}
int main() {
    char in[100], post[100];
    int ch;
    do {
        printf("\n1.Convert & Evaluate 2.Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("Enter infix (single digits): "); scanf("%s", in);
            infixToPostfix(in, post);
            printf("Postfix = %s\nValue   = %d\n", post, evaluate(post));
        }
    } while (ch != 2);
    return 0;
}

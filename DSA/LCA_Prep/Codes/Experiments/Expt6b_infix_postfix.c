#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* ---- Stack ADT ---- */
int isEmpty() { return top == -1; }
int isFull()  { return top == MAX - 1; }

void push(char x) {
    if (isFull()) printf("Stack overflow\n");
    else stack[++top] = x;
}

char pop() {
    if (isEmpty()) return '\0';
    return stack[top--];
}

char peek() {
    if (isEmpty()) return '\0';
    return stack[top];
}

/* ---- Priorities ---- */
int getICP(char op) {                  /* In-Coming Priority */
    if (op == '(' || op == '^') return 4;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return -1;
}

int getISP(char op) {                  /* In-Stack Priority */
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    if (op == '(') return 0;
    return -1;
}

void infixToPostfix(char infix[]) {
    char postfix[MAX], x;
    int i, j = 0;
    top = -1;
    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isalnum(c))
            postfix[j++] = c;                          /* operand -> output   */
        else if (c == ')') {
            while ((x = pop()) != '(' && x != '\0')    /* pop till '('        */
                postfix[j++] = x;
        } else {
            while (!isEmpty() && getISP(peek()) >= getICP(c))
                postfix[j++] = pop();                  /* pop higher/equal    */
            push(c);
        }
    }
    while (!isEmpty())
        postfix[j++] = pop();                          /* empty the stack     */
    postfix[j] = '\0';
    printf("Postfix Expression: %s\n", postfix);
}

int main() {
    int ch;
    char infix[MAX];
    do {
        printf("\n1.Infix to Postfix 2.Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("Enter Infix Expression (no spaces): ");
            scanf("%s", infix);
            infixToPostfix(infix);
        }
    } while (ch != 2);
    return 0;
}

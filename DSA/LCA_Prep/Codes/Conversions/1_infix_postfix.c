#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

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
    int j = 0;
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isalnum(c))
            postfix[j++] = c;                          /* operand -> output */
        else if (c == ')') {
            while ((x = pop()) != '(' && x != '\0')    /* pop till '('      */
                postfix[j++] = x;
        } else {
            while (!isEmpty() && getISP(peek()) >= getICP(c))
                postfix[j++] = pop();
            push(c);
        }
    }
    while (!isEmpty())
        postfix[j++] = pop();
    postfix[j] = '\0';
    printf("Postfix Expression: %s\n", postfix);
}

int main() {
    char infix[MAX];
    printf("Enter Infix Expression (no spaces): ");
    scanf("%s", infix);
    infixToPostfix(infix);
    return 0;
}

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

int isEmpty() { return top == -1; }

void push(char x) {
    if (top == MAX - 1) printf("Stack overflow\n");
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

int prec(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                                   /* '(' */
}

void reverse(char s[]) {
    int i = 0, j = strlen(s) - 1;
    char t;
    while (i < j) { t = s[i]; s[i] = s[j]; s[j] = t; i++; j--; }
}

void infixToPrefix(char infix[]) {
    char prefix[MAX], x;
    int j = 0;

    reverse(infix);                             /* 1. reverse the infix      */
    for (int i = 0; infix[i] != '\0'; i++) {    /* 2. swap ( and )           */
        if (infix[i] == '(') infix[i] = ')';
        else if (infix[i] == ')') infix[i] = '(';
    }

    for (int i = 0; infix[i] != '\0'; i++) {    /* 3. postfix-like scan      */
        char c = infix[i];
        if (isalnum(c))
            prefix[j++] = c;
        else if (c == '(')
            push(c);
        else if (c == ')') {
            while ((x = pop()) != '(' && x != '\0')
                prefix[j++] = x;
        } else {
            /* pop only HIGHER priority; for '^' also pop EQUAL */
            while (!isEmpty() && peek() != '(' &&
                   (prec(peek()) > prec(c) || (prec(peek()) == prec(c) && c == '^')))
                prefix[j++] = pop();
            push(c);
        }
    }
    while (!isEmpty())
        prefix[j++] = pop();
    prefix[j] = '\0';

    reverse(prefix);                            /* 4. reverse the result     */
    printf("Prefix Expression: %s\n", prefix);
}

int main() {
    char infix[MAX];
    printf("Enter Infix Expression (no spaces): ");
    scanf("%s", infix);
    infixToPrefix(infix);
    return 0;
}

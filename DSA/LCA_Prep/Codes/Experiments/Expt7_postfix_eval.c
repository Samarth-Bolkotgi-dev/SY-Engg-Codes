#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int x) {
    if (top == MAX - 1) printf("Stack overflow\n");
    else stack[++top] = x;
}

int pop() {
    if (top == -1) { printf("Stack underflow\n"); return 0; }
    return stack[top--];
}

int evaluate(char post[]) {
    int a, b;
    top = -1;
    for (int i = 0; post[i] != '\0'; i++) {
        char c = post[i];
        if (isdigit(c))
            push(c - '0');                 /* char digit -> int */
        else {
            b = pop();                     /* second operand is popped first */
            a = pop();
            switch (c) {
            case '+': push(a + b); break;
            case '-': push(a - b); break;
            case '*': push(a * b); break;
            case '/': push(a / b); break;
            case '^': push((int)pow(a, b)); break;
            default: printf("Invalid operator %c\n", c);
            }
        }
    }
    return pop();                          /* final answer */
}

int main() {
    int ch;
    char post[MAX];
    do {
        printf("\n1.Evaluate Postfix 2.Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("Enter Postfix (single digits, no spaces): ");
            scanf("%s", post);
            printf("Result = %d\n", evaluate(post));
        }
    } while (ch != 2);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int stack[100], top = -1;
void push(int x) { stack[++top] = x; }
int  pop()       { return stack[top--]; }

int evaluate(char post[]) {          /* tokens separated by spaces: "12 3 + 4 *" */
    char *tok = strtok(post, " ");
    int a, b;
    top = -1;
    while (tok != NULL) {
        if (isdigit(tok[0]))
            push(atoi(tok));             /* whole number, not one digit */
        else {
            b = pop(); a = pop();
            switch (tok[0]) {
            case '+': push(a + b); break;
            case '-': push(a - b); break;
            case '*': push(a * b); break;
            case '/': push(a / b); break;
            }
        }
        tok = strtok(NULL, " ");
    }
    return pop();
}

int main() {
    char post[100];
    printf("Enter postfix (space separated): ");
    scanf(" %[^\n]", post);
    printf("Result = %d\n", evaluate(post));
    return 0;
}

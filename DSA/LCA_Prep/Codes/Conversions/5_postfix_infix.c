#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX][MAX];                  /* stack of strings */
int top = -1;

void push(char item[]) {
    if (top == MAX - 1) printf("Stack overflow\n");
    else strcpy(stack[++top], item);
}

void pop(char item[]) {
    if (top == -1) item[0] = '\0';
    else strcpy(item, stack[top--]);
}

/* postfix -> infix : scan LEFT to RIGHT, result = (op1 operator op2) */
void postfixToInfix(char post[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    for (int i = 0; post[i] != '\0'; i++) {
        ch[0] = post[i];
        if (isalnum(post[i])) push(ch);
        else {
            pop(op2); pop(op1);                 /* 1st pop = right operand */
            strcpy(temp, "("); strcat(temp, op1); strcat(temp, ch);
            strcat(temp, op2); strcat(temp, ")");
            push(temp);
        }
    }
    pop(temp);
    printf("Infix Expression: %s\n", temp);
}

int main() {
    char e[MAX];
    printf("Enter Postfix Expression (no spaces): ");
    scanf("%s", e);
    postfixToInfix(e);
    return 0;
}

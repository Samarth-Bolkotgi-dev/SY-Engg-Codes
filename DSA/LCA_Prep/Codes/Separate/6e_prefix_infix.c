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

/* prefix -> infix : scan RIGHT to LEFT, result = (op1 operator op2) */
void prefixToInfix(char pre[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    for (int i = strlen(pre) - 1; i >= 0; i--) {
        ch[0] = pre[i];
        if (isalnum(pre[i])) push(ch);
        else {
            pop(op1); pop(op2);                 /* 1st pop = left operand */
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
    printf("Enter Prefix Expression (no spaces): ");
    scanf("%s", e);
    prefixToInfix(e);
    return 0;
}

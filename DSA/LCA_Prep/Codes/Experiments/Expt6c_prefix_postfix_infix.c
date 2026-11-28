#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX][MAX];                  /* stack of strings (sub-expressions) */
int top = -1;

void push(char item[]) {
    if (top == MAX - 1) printf("Stack overflow\n");
    else strcpy(stack[++top], item);
}

void pop(char item[]) {
    if (top == -1) item[0] = '\0';
    else strcpy(item, stack[top--]);
}

/* prefix -> postfix : scan RIGHT to LEFT, result = op1 op2 operator */
void prefixToPostfix(char pre[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    top = -1;
    for (int i = strlen(pre) - 1; i >= 0; i--) {
        ch[0] = pre[i];
        if (isalnum(pre[i])) push(ch);
        else {
            pop(op1); pop(op2);                        /* 1st pop = left operand */
            strcpy(temp, op1); strcat(temp, op2); strcat(temp, ch);
            push(temp);
        }
    }
    pop(temp);
    printf("Postfix Expression: %s\n", temp);
}

/* postfix -> infix : scan LEFT to RIGHT, result = (op1 operator op2) */
void postfixToInfix(char post[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    top = -1;
    for (int i = 0; post[i] != '\0'; i++) {
        ch[0] = post[i];
        if (isalnum(post[i])) push(ch);
        else {
            pop(op2); pop(op1);                        /* 1st pop = right operand */
            strcpy(temp, "("); strcat(temp, op1); strcat(temp, ch);
            strcat(temp, op2); strcat(temp, ")");
            push(temp);
        }
    }
    pop(temp);
    printf("Infix Expression: %s\n", temp);
}

/* BACKUP: prefix -> infix : scan RIGHT to LEFT, result = (op1 operator op2) */
void prefixToInfix(char pre[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    top = -1;
    for (int i = strlen(pre) - 1; i >= 0; i--) {
        ch[0] = pre[i];
        if (isalnum(pre[i])) push(ch);
        else {
            pop(op1); pop(op2);
            strcpy(temp, "("); strcat(temp, op1); strcat(temp, ch);
            strcat(temp, op2); strcat(temp, ")");
            push(temp);
        }
    }
    pop(temp);
    printf("Infix Expression: %s\n", temp);
}

/* BACKUP: postfix -> prefix : scan LEFT to RIGHT, result = operator op1 op2 */
void postfixToPrefix(char post[]) {
    char op1[MAX], op2[MAX], temp[MAX], ch[2] = " ";
    top = -1;
    for (int i = 0; post[i] != '\0'; i++) {
        ch[0] = post[i];
        if (isalnum(post[i])) push(ch);
        else {
            pop(op2); pop(op1);
            strcpy(temp, ch); strcat(temp, op1); strcat(temp, op2);
            push(temp);
        }
    }
    pop(temp);
    printf("Prefix Expression: %s\n", temp);
}

int main() {
    int ch;
    char e[MAX];
    do {
        printf("\n1.Prefix->Postfix 2.Postfix->Infix 3.Prefix->Infix 4.Postfix->Prefix 5.Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch >= 1 && ch <= 4) { printf("Enter expression (no spaces): "); scanf("%s", e); }
        switch (ch) {
        case 1: prefixToPostfix(e); break;
        case 2: postfixToInfix(e); break;
        case 3: prefixToInfix(e); break;
        case 4: postfixToPrefix(e); break;
        case 5: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 5);
    return 0;
}

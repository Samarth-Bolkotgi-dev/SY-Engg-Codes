#include <stdio.h>
#include <ctype.h>
#include <math.h>

char cst[100]; int ctop = -1;               /* char stack: operators   */
int  ist[100]; int itop = -1;               /* int stack:  evaluation  */

void cpush(char x) { cst[++ctop] = x; }
char cpop()        { return ctop == -1 ? '\0' : cst[ctop--]; }
void ipush(int x)  { ist[++itop] = x; }
int  ipop()        { return ist[itop--]; }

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
        else if (c == ')') { while ((x = cpop()) != '(' && x != '\0') post[j++] = x; }
        else {
            while (ctop != -1 && getISP(cst[ctop]) >= getICP(c)) post[j++] = cpop();
            cpush(c);
        }
    }
    while (ctop != -1) post[j++] = cpop();
    post[j] = '\0';
}
int evaluate(char post[]) {
    int a, b;
    for (int i = 0; post[i] != '\0'; i++) {
        char c = post[i];
        if (isdigit(c)) ipush(c - '0');
        else {
            b = ipop(); a = ipop();
            switch (c) {
            case '+': ipush(a + b); break;
            case '-': ipush(a - b); break;
            case '*': ipush(a * b); break;
            case '/': ipush(a / b); break;
            case '^': ipush((int)pow(a, b)); break;
            }
        }
    }
    return ipop();
}
int main() {
    char in[100], post[100];
    printf("Enter infix with single-digit numbers: "); scanf("%s", in);
    infixToPostfix(in, post);
    printf("Postfix = %s\n", post);
    printf("Value   = %d\n", evaluate(post));
    return 0;
}

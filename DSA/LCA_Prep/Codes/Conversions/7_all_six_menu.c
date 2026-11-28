#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

/* ---------- char stack: for infix -> postfix / prefix ---------- */
char cst[MAX];
int ctop = -1;
void cpush(char x) { cst[++ctop] = x; }
char cpop()        { return ctop == -1 ? '\0' : cst[ctop--]; }
char cpeek()       { return ctop == -1 ? '\0' : cst[ctop]; }

/* ---------- string stack: for prefix / postfix -> others ---------- */
char sst[MAX][MAX];
int stop = -1;
void spush(char s[]) { strcpy(sst[++stop], s); }
void spop(char s[])  { if (stop == -1) s[0] = '\0'; else strcpy(s, sst[stop--]); }

int prec(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void reverse(char s[]) {
    int i = 0, j = strlen(s) - 1; char t;
    while (i < j) { t = s[i]; s[i++] = s[j]; s[j--] = t; }
}

/* 1. infix -> postfix */
void infixToPostfix(char in[], char out[]) {
    int j = 0; char x;
    ctop = -1;
    for (int i = 0; in[i]; i++) {
        char c = in[i];
        if (isalnum(c)) out[j++] = c;
        else if (c == '(') cpush(c);
        else if (c == ')') { while ((x = cpop()) != '(' && x != '\0') out[j++] = x; }
        else {
            /* pop higher or equal priority; '^' is right-assoc so pop only higher */
            while (ctop != -1 && cpeek() != '(' &&
                   (prec(cpeek()) > prec(c) || (prec(cpeek()) == prec(c) && c != '^')))
                out[j++] = cpop();
            cpush(c);
        }
    }
    while (ctop != -1) out[j++] = cpop();
    out[j] = '\0';
}

/* 2. infix -> prefix : reverse, swap brackets, scan, reverse */
void infixToPrefix(char in[], char out[]) {
    char e[MAX]; int j = 0; char x;
    strcpy(e, in);
    reverse(e);
    for (int i = 0; e[i]; i++) {
        if (e[i] == '(') e[i] = ')';
        else if (e[i] == ')') e[i] = '(';
    }
    ctop = -1;
    for (int i = 0; e[i]; i++) {
        char c = e[i];
        if (isalnum(c)) out[j++] = c;
        else if (c == '(') cpush(c);
        else if (c == ')') { while ((x = cpop()) != '(' && x != '\0') out[j++] = x; }
        else {
            /* pop only higher priority; for '^' also pop equal */
            while (ctop != -1 && cpeek() != '(' &&
                   (prec(cpeek()) > prec(c) || (prec(cpeek()) == prec(c) && c == '^')))
                out[j++] = cpop();
            cpush(c);
        }
    }
    while (ctop != -1) out[j++] = cpop();
    out[j] = '\0';
    reverse(out);
}

/* 3-6. prefix/postfix -> others (stack of strings) */
void fromPrefix(char pre[], char out[], int toInfix) {      /* scan right to left */
    char op1[MAX], op2[MAX], t[MAX], ch[2] = " ";
    stop = -1;
    for (int i = strlen(pre) - 1; i >= 0; i--) {
        ch[0] = pre[i];
        if (isalnum(pre[i])) spush(ch);
        else {
            spop(op1); spop(op2);                            /* op1 = left */
            if (toInfix) { strcpy(t, "("); strcat(t, op1); strcat(t, ch); strcat(t, op2); strcat(t, ")"); }
            else         { strcpy(t, op1); strcat(t, op2); strcat(t, ch); }
            spush(t);
        }
    }
    spop(out);
}

void fromPostfix(char post[], char out[], int toInfix) {    /* scan left to right */
    char op1[MAX], op2[MAX], t[MAX], ch[2] = " ";
    stop = -1;
    for (int i = 0; post[i]; i++) {
        ch[0] = post[i];
        if (isalnum(post[i])) spush(ch);
        else {
            spop(op2); spop(op1);                            /* op2 = right */
            if (toInfix) { strcpy(t, "("); strcat(t, op1); strcat(t, ch); strcat(t, op2); strcat(t, ")"); }
            else         { strcpy(t, ch); strcat(t, op1); strcat(t, op2); }
            spush(t);
        }
    }
    spop(out);
}

int main() {
    int ch;
    char e[MAX], r[MAX];
    do {
        printf("\n1.Infix->Postfix 2.Infix->Prefix 3.Prefix->Infix\n");
        printf("4.Prefix->Postfix 5.Postfix->Infix 6.Postfix->Prefix 7.Exit\nEnter choice: ");
        scanf("%d", &ch);
        if (ch < 1 || ch > 6) continue;
        printf("Enter expression (no spaces): ");
        scanf("%s", e);
        switch (ch) {
        case 1: infixToPostfix(e, r); break;
        case 2: infixToPrefix(e, r);  break;
        case 3: fromPrefix(e, r, 1);  break;
        case 4: fromPrefix(e, r, 0);  break;
        case 5: fromPostfix(e, r, 1); break;
        case 6: fromPostfix(e, r, 0); break;
        }
        printf("Result: %s\n", r);
    } while (ch != 7);
    return 0;
}

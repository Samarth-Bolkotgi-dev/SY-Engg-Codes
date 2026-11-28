#include <stdio.h>
#define MAX 100

int stack[MAX];
int top = -1;

int isEmpty() { return top == -1; }
int isFull()  { return top == MAX - 1; }

void push(int x) {
    if (isFull()) printf("Stack overflow\n");
    else { stack[++top] = x; printf("%d pushed\n", x); }
}

void pop() {
    if (isEmpty()) printf("Stack underflow\n");
    else printf("%d popped\n", stack[top--]);
}

void display() {
    if (isEmpty()) { printf("Stack is empty\n"); return; }
    printf("Stack (top to bottom): ");
    for (int i = top; i >= 0; i--) printf("%d ", stack[i]);
    printf("\n");
}

int main() {
    int ch, x;
    do {
        printf("\n1.Push 2.Pop 3.Display 4.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Enter value: "); scanf("%d", &x); push(x); break;
        case 2: pop(); break;
        case 3: display(); break;
        case 4: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 4);
    return 0;
}

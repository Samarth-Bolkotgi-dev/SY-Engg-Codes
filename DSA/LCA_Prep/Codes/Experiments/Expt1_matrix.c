#include <stdio.h>

void accept(int a[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            scanf("%d", &a[i][j]);
}

void print(int a[10][10], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
}

void add(int a[10][10], int b[10][10], int s[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            s[i][j] = a[i][j] + b[i][j];
}

void subtract(int a[10][10], int b[10][10], int s[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            s[i][j] = a[i][j] - b[i][j];
}

void multiply(int a[10][10], int b[10][10], int m[10][10], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++) {
            m[i][j] = 0;
            for (int k = 0; k < c1; k++)
                m[i][j] += a[i][k] * b[k][j];
        }
}

void transpose(int a[10][10], int t[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            t[j][i] = a[i][j];
}

int main() {
    int a[10][10], b[10][10], res[10][10];
    int r1, c1, r2, c2, ch;

    printf("Enter rows and columns of A: "); scanf("%d %d", &r1, &c1);
    printf("Enter elements of A:\n");      accept(a, r1, c1);
    printf("Enter rows and columns of B: "); scanf("%d %d", &r2, &c2);
    printf("Enter elements of B:\n");      accept(b, r2, c2);

    do {
        printf("\n1.Add 2.Subtract 3.Multiply 4.Transpose of A 5.Exit\nEnter choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1:
            if (r1 != r2 || c1 != c2) { printf("Order must be same\n"); break; }
            add(a, b, res, r1, c1);
            printf("A + B:\n"); print(res, r1, c1);
            break;
        case 2:
            if (r1 != r2 || c1 != c2) { printf("Order must be same\n"); break; }
            subtract(a, b, res, r1, c1);
            printf("A - B:\n"); print(res, r1, c1);
            break;
        case 3:
            if (c1 != r2) { printf("Multiplication not possible (c1 != r2)\n"); break; }
            multiply(a, b, res, r1, c1, c2);
            printf("A x B:\n"); print(res, r1, c2);
            break;
        case 4:
            transpose(a, res, r1, c1);
            printf("Transpose of A:\n"); print(res, c1, r1);   /* rows and cols swap */
            break;
        case 5: printf("Exiting...\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 5);
    return 0;
}

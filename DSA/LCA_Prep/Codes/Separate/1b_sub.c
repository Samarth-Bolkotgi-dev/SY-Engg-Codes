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

void subtract(int a[10][10], int b[10][10], int s[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            s[i][j] = a[i][j] - b[i][j];
}

int main() {
    int a[10][10], b[10][10], s[10][10], r, c;
    printf("Enter rows and columns: "); scanf("%d %d", &r, &c);
    printf("Enter matrix A:\n"); accept(a, r, c);
    printf("Enter matrix B:\n"); accept(b, r, c);
    subtract(a, b, s, r, c);
    printf("A - B:\n"); print(s, r, c);
    return 0;
}

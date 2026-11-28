#include <stdio.h>

int a[10][10], sp[50][3], tr[50][3];
int r, c;

void accept() {
    printf("Enter rows and columns: "); scanf("%d %d", &r, &c);
    printf("Enter matrix elements:\n");
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            scanf("%d", &a[i][j]);
}

int compact() {                       /* triplet form, returns no. of non-zero terms */
    int k = 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            if (a[i][j] != 0) {
                sp[k][0] = i; sp[k][1] = j; sp[k][2] = a[i][j];
                k++;
            }
    sp[0][0] = r; sp[0][1] = c; sp[0][2] = k - 1;
    return k - 1;
}

void display(int s[50][3]) {
    printf("Row\tCol\tValue\n");
    for (int i = 0; i <= s[0][2]; i++)
        printf("%d\t%d\t%d\n", s[i][0], s[i][1], s[i][2]);
}

void simpleTranspose(int s[50][3], int t[50][3]) {
    int k = 1, n = s[0][2];
    t[0][0] = s[0][1]; t[0][1] = s[0][0]; t[0][2] = n;
    for (int col = 0; col < s[0][1]; col++)       /* for every column   */
        for (int i = 1; i <= n; i++)               /* scan all the terms */
            if (s[i][1] == col) {
                t[k][0] = s[i][1]; t[k][1] = s[i][0]; t[k][2] = s[i][2];
                k++;
            }
}

int main() {
    accept();
    compact();
    printf("Triplet form:\n"); display(sp);
    simpleTranspose(sp, tr);
    printf("Simple Transpose:\n"); display(tr);
    return 0;
}

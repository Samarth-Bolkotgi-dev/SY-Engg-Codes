#include <stdio.h>

int readSparse(int s[50][3]) {              /* user types the triplets directly */
    printf("Enter rows, cols, no. of non-zero terms: ");
    scanf("%d %d %d", &s[0][0], &s[0][1], &s[0][2]);
    printf("Enter row col value (row-wise order):\n");
    for (int i = 1; i <= s[0][2]; i++) scanf("%d %d %d", &s[i][0], &s[i][1], &s[i][2]);
    return s[0][2];
}
void display(int s[50][3]) {
    printf("Row\tCol\tValue\n");
    for (int i = 0; i <= s[0][2]; i++) printf("%d\t%d\t%d\n", s[i][0], s[i][1], s[i][2]);
}
void copyTerm(int d[50][3], int k, int s[50][3], int i) {
    d[k][0] = s[i][0]; d[k][1] = s[i][1]; d[k][2] = s[i][2];
}
void addSparse(int a[50][3], int b[50][3], int c[50][3]) {   /* merge like polynomial addition */
    int i = 1, j = 1, k = 1;
    while (i <= a[0][2] && j <= b[0][2]) {
        int pa = a[i][0] * a[0][1] + a[i][1];  /* position = row*cols + col */
        int pb = b[j][0] * b[0][1] + b[j][1];
        if (pa < pb)      copyTerm(c, k++, a, i++);
        else if (pa > pb) copyTerm(c, k++, b, j++);
        else {                                 /* same (row,col): add values */
            int v = a[i][2] + b[j][2];
            if (v != 0) { copyTerm(c, k, a, i); c[k][2] = v; k++; }
            i++; j++;
        }
    }
    while (i <= a[0][2]) copyTerm(c, k++, a, i++);
    while (j <= b[0][2]) copyTerm(c, k++, b, j++);
    c[0][0] = a[0][0]; c[0][1] = a[0][1]; c[0][2] = k - 1;
}
int main() {
    int a[50][3], b[50][3], c[50][3];
    printf("Sparse matrix A\n"); readSparse(a);
    printf("Sparse matrix B\n"); readSparse(b);
    if (a[0][0] != b[0][0] || a[0][1] != b[0][1]) { printf("Order must be same\n"); return 0; }
    addSparse(a, b, c);
    printf("A + B (triplet form):\n"); display(c);
    return 0;
}

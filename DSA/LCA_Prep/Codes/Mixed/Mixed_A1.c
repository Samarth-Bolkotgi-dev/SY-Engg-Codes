#include <stdio.h>

void accept(int a[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) scanf("%d", &a[i][j]);
}
void add(int a[10][10], int b[10][10], int s[10][10], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) s[i][j] = a[i][j] + b[i][j];
}
void print(int a[10][10], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) printf("%d ", a[i][j]);
        printf("\n");
    }
}
int compact(int a[10][10], int r, int c, int sp[50][3]) {
    int k = 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            if (a[i][j] != 0) { sp[k][0] = i; sp[k][1] = j; sp[k][2] = a[i][j]; k++; }
    sp[0][0] = r; sp[0][1] = c; sp[0][2] = k - 1;
    return k - 1;
}
void display(int s[50][3]) {
    printf("Row\tCol\tValue\n");
    for (int i = 0; i <= s[0][2]; i++) printf("%d\t%d\t%d\n", s[i][0], s[i][1], s[i][2]);
}
void fastTranspose(int s[50][3], int t[50][3]) {
    int total[10] = {0}, index[11], n = s[0][2], cols = s[0][1];
    t[0][0] = cols; t[0][1] = s[0][0]; t[0][2] = n;
    for (int i = 1; i <= n; i++) total[s[i][1]]++;
    index[0] = 1;
    for (int i = 1; i <= cols; i++) index[i] = index[i - 1] + total[i - 1];
    for (int i = 1; i <= n; i++) {
        int p = index[s[i][1]]++;
        t[p][0] = s[i][1]; t[p][1] = s[i][0]; t[p][2] = s[i][2];
    }
}
int main() {
    int a[10][10], b[10][10], s[10][10], sp[50][3], tr[50][3], r, c, n;
    printf("Enter rows and columns: "); scanf("%d %d", &r, &c);
    printf("Enter matrix A:\n"); accept(a, r, c);
    printf("Enter matrix B:\n"); accept(b, r, c);
    add(a, b, s, r, c);
    printf("A + B:\n"); print(s, r, c);
    n = compact(s, r, c, sp);
    if (n > (r * c) / 2) { printf("Sum is NOT sparse (%d non-zero)\n", n); return 0; }
    printf("Sum is sparse. Triplet form:\n"); display(sp);
    fastTranspose(sp, tr);
    printf("Fast transpose:\n"); display(tr);
    return 0;
}

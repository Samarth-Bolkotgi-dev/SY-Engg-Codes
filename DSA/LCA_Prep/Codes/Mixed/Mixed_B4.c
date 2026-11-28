#include <stdio.h>

int a[10][10], t[10][10], m[10][10], sp[50][3], tr[50][3], r, c;

void accept() {
    printf("Enter rows and columns: "); scanf("%d %d", &r, &c);
    printf("Enter matrix:\n");
    for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) scanf("%d", &a[i][j]);
}
void print(int x[10][10], int rr, int cc) {
    for (int i = 0; i < rr; i++) { for (int j = 0; j < cc; j++) printf("%d ", x[i][j]); printf("\n"); }
}
void transpose() { for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) t[j][i] = a[i][j]; }
void multiply() {                                  /* A (r x c) * At (c x r) = r x r */
    for (int i = 0; i < r; i++)
        for (int j = 0; j < r; j++) {
            m[i][j] = 0;
            for (int k = 0; k < c; k++) m[i][j] += a[i][k] * t[k][j];
        }
}
int compact() {
    int k = 1;
    for (int i = 0; i < r; i++) for (int j = 0; j < c; j++)
        if (a[i][j]) { sp[k][0] = i; sp[k][1] = j; sp[k][2] = a[i][j]; k++; }
    sp[0][0] = r; sp[0][1] = c; sp[0][2] = k - 1;
    return k - 1;
}
void display(int s[50][3]) {
    printf("Row\tCol\tValue\n");
    for (int i = 0; i <= s[0][2]; i++) printf("%d\t%d\t%d\n", s[i][0], s[i][1], s[i][2]);
}
void fastTranspose() {
    int total[10] = {0}, index[11], n = sp[0][2];
    tr[0][0] = c; tr[0][1] = r; tr[0][2] = n;
    for (int i = 1; i <= n; i++) total[sp[i][1]]++;
    index[0] = 1;
    for (int i = 1; i <= c; i++) index[i] = index[i - 1] + total[i - 1];
    for (int i = 1; i <= n; i++) {
        int p = index[sp[i][1]]++;
        tr[p][0] = sp[i][1]; tr[p][1] = sp[i][0]; tr[p][2] = sp[i][2];
    }
}
void sortByValue() {                               /* selection sort on triplet rows 1..n */
    int s[50][3], n = sp[0][2], p, tmp;
    for (int i = 0; i <= n; i++) for (int k = 0; k < 3; k++) s[i][k] = sp[i][k];
    for (int i = 1; i < n; i++) {
        p = i;
        for (int j = i + 1; j <= n; j++) if (s[j][2] < s[p][2]) p = j;
        for (int k = 0; k < 3; k++) { tmp = s[i][k]; s[i][k] = s[p][k]; s[p][k] = tmp; }
    }
    printf("Non-zero elements by value:\n"); display(s);
}
int main() {
    accept();
    transpose();
    printf("Transpose:\n"); print(t, c, r);
    multiply();
    printf("A x At:\n"); print(m, r, r);
    int n = compact();
    if (n > (r * c) / 2) { printf("A is not sparse\n"); return 0; }
    printf("A is sparse. Triplet:\n"); display(sp);
    fastTranspose();
    printf("Fast transpose:\n"); display(tr);
    sortByValue();
    return 0;
}

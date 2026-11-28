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

int main() {
    int n;
    accept();
    n = compact();
    printf("Non-zero elements = %d out of %d\n", n, r * c);
    if (n <= (r * c) / 2) {
        printf("It is a SPARSE matrix\nTriplet (compact) form:\n");
        display(sp);
    } else
        printf("It is NOT a sparse matrix\n");
    return 0;
}

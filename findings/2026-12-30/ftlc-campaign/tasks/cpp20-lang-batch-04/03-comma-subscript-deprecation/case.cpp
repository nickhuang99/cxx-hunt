// P1161R3 Deprecate comma operator in subscripts — a[b,c] deprecated; a[b][c] fine.
#include <cstdio>
int main() {
    int arr[9] = {0,1,2,3,4,5,6,7,8};
    int m[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    int i = 1, j = 2;
    int x = arr[(i, j)];      // deprecated comma in subscript in C++20 (still valid)
    int y = m[i][j];          // chained subscript OK
    int k = (arr[i]);         // parentheses, no comma
    printf("%d %d %d\n", x, y, k);
    return 0;
}

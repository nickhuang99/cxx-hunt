#include <stdio.h>
int x, y, n, *p = &y;
int f(int *a, int *b, int *c, int d)
{
    int t = *b;
    *a = 1;
    *c = 2;
    if (d)
        t += f(a, b, c, d - 1) + f(a, b, c, d - 1);
    return t;
}
int main(void)
{
    y = 20;
    printf("%d\n", f(&x, p, &y, n));
}

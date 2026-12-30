#include <cstdio>
// P2795R5: [[indeterminate]] marks storage as indeterminate rather than erroneous.
int f(int p [[indeterminate]]);
int f(int p) { return p; }
int main() {
    int x [[indeterminate]] = 5;
    printf("%d %d\n", x, f(0));
    return (x == 5 && f(0) == 0) ? 0 : 1;
}

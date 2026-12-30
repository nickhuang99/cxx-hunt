#include <cstdio>
// P2864R2: arithmetic between different enumeration types or enum and floating-point is ill-formed
// (C++26 [expr.arith.conv] stage 3); enum + int is still valid via integral promotion.
enum E { A = 1, B = 2 };
int main() {
    int x = A + 1;
    int y = B - A;
    printf("%d %d\n", x, y);
    return (x == 2 && y == 1) ? 0 : 1;
}

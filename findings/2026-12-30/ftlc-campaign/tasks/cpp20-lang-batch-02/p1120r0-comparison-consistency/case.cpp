// P1120R0 Consistency improvements for comparisons (C++20)
// [why] P1120R0 deprecates two-way comparison of arrays and arithmetic
// conversion between enum and floating types, and (its wording change to
// [expr.spaceship]) permits three-way comparison between an unscoped
// enumeration and an integral type (WG21 P1120R0; cppreference
// language/operator_comparison.html; compilers: gcc 10, clang 8 partial).
#include <cstdio>

enum E { e0 = 1, e1 = 2 };

int main() {
    E x = e0;
    // deprecated in C++20 but still valid: enum vs floating two-way comparison
    bool b = x < 3.7;
    // deprecated in C++20 but still valid: array two-way comparison (compares
    // addresses, not contents)
    int arr1[2] = {1, 2}, arr2[2] = {1, 2};
    bool ab = arr1 == arr2;
    // ordinary enum two-way comparison (not deprecated)
    bool ae = e0 < e1;
    std::printf("%d %d %d\n", (int)b, (int)ab, (int)ae);
    return 0;
}

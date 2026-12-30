// P1946R0 Allow defaulting comparisons by value (DR20)
// A defaulted comparison operator may take its parameters by value: friend bool operator==(S, S) = default;
// ISO C++20 [class.compare.default]/1.3 "two parameters of type const C& or two parameters of type C".
#include <cstdio>
struct S {
    int v;
    bool operator==(S other) const { return v == other.v; }      // user-defined, by value
    friend bool operator==(S, S) = default;                       // defaulted, by value -> ambiguous?
};
struct D {
    int v;
    friend bool operator==(D, D) = default;                       // defaulted by value (P1946R0)
};
int main() {
    D a{1}, b{1}, c{2};
    printf("%d %d\n", a == b, a == c);
    (void)S{0};
    return 0;
}

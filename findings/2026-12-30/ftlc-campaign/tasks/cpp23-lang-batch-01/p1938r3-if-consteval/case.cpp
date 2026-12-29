// P1938R3: if consteval (C++23)
// Why: __builtin_is_constant_evaluated() was non-portable; C++20 gave
// std::is_constant_evaluated(), but you still had to write
// "if (std::is_constant_evaluated()) {...} else {...}" where the true branch
// needs immediate-function semantics (consteval calls). if consteval gives a
// language construct: the true branch is evaluated only during constant
// evaluation, the false branch only at run time.
#include <cstdio>

consteval int immediate(int n) { return n * 10; }

constexpr int f(int n) {
    if consteval {
        return immediate(n) + 1;      // constant-evaluated path
    } else {
        return n + 2;                 // runtime path
    }
}

// if !consteval (negated form) is also P1938R3
constexpr int g(int n) {
    if !consteval {
        return n + 100;
    } else {
        return n + 200;
    }
}

// if consteval as a statement (not just an if-statement chain)
constexpr int h(int n) {
    int r = 0;
    if consteval {
        r = immediate(n);
    } else {
        r = n;
    }
    return r;
}

int main() {
    constexpr int a = f(3);           // constant evaluation: 31
    int b = f(3);                     // runtime call of constexpr fn: 5
    constexpr int c = g(3);           // 203
    int d = g(3);                     // 103
    constexpr int e = h(4);           // 40
    int k = h(4);                     // 4
    std::printf("a=%d b=%d c=%d d=%d e=%d k=%d\n", a, b, c, d, e, k);
    return 0;
}

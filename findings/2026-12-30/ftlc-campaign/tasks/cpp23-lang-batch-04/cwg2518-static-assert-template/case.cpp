// CWG2518 / P2593R1: static_assert of a non-value-dependent false expression in a
// template context is well-formed until instantiated; and in a discarded if-constexpr branch.
#include <cstdio>

template <class T>
struct bad_type {
    static_assert(false, "error on instantiation");   // OK because of CWG2518/P2593R1
};

template <class T>
void f() {
    static_assert(false);                              // non-value-dependent, in template: OK
}

template <class T>
struct good {
    static_assert(sizeof(T) >= 1);
};

template <class T>
void check(T) {
    if constexpr (sizeof(T) > 100) {
        static_assert(false, "unreachable");
    }
}

int main() {
    good<int> g;
    (void)g;
    check(1);
    std::printf("ok\n");
    return 0;
}

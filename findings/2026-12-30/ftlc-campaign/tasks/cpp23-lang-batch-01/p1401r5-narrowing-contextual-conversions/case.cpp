// P1401R5: Narrowing contextual conversions to bool (C++23)
// Why: static_assert and if constexpr required a "converted constant
// expression of type bool", where a narrowing integral conversion to bool
// (e.g. the constant 2, which does not fit in bool) was ill-formed.
// C++23 allows any contextual conversion to bool that is a constant
// expression — the same rule elsewhere in the language.
#include <cstdio>

template <int N>
constexpr bool non_narrow() {
    if constexpr (N) {            // int->bool conversion of constant N
        return true;
    } else {
        return false;
    }
}

int main() {
    static_assert(1);              // ok in all standards (1 fits bool)
    static_assert(2);              // narrowing int->bool: C++23 only
    static_assert(non_narrow<3>()); // if constexpr (3): C++23 only
    static_assert(1 + 1);          // constant 2: C++23 only

    std::printf("ok=%d\n", (int)(non_narrow<3>() && non_narrow<0>() == false));
    return 0;
}

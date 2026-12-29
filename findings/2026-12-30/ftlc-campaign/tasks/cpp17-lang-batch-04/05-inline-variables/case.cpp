// FTLC C++17 language batch-04 · 05 Inline variables (P0386R2, [dcl.inline])
// Why: header-only code can define one shared object (inline int x = ...; / inline static int
//      member; / constexpr static data member) without an out-of-line definition or ODR breakage.
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/inline.html (Inline variables, since C++17)
// This is a multi-TU test: header.h is included by case.cpp and tu2.cpp; the inline variable
// must denote ONE object across translation units.
#include "header.h"
#include <cstdio>

#if !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L
#error "__cpp_inline_variables (201606L) missing"
#endif

int g_plain = 100;  // ordinary variable, one definition (case.cpp only)

int main() {
    shared_counter += 1;
    std::printf("tu_shared %d %d %d\n", shared_counter,
                &shared_counter == tu2_counter_ref(), from_tu2());
    std::printf("tu_plain %d\n", tu2_plain());
    // inline static data member is one object with external linkage
    S::n += 2;
    std::printf("S_n %d %d %d\n", S::n, &S::n == tu2_s_n_ref(), S::address_is_same());
    // constexpr static data member is implicitly inline (odr-usable)
    std::printf("K %d\n", (int)sizeof(S::K) + (int)S::K);
    return 0;
}

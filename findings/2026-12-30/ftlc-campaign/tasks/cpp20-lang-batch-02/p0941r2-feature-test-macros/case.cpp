// P0941R2 Integrating feature-test macros (C++20)
// [why] Standard makes <version> / __cpp_* macros normative: each C++20
// feature defines its feature-test macro in the headers it applies to.
// (Known #701: ftlc FTM macro values differ; functional check here.)
#include <cstdio>
#include <version>

int main() {
#ifdef __cpp_char8_t
    std::printf("char8_t=%ld ", (long)__cpp_char8_t);
#else
    std::printf("char8_t=missing ");
#endif
#ifdef __cpp_constexpr
    std::printf("constexpr=%ld ", (long)__cpp_constexpr);
#else
    std::printf("constexpr=missing ");
#endif
#ifdef __cpp_lib_is_constant_evaluated
    std::printf("ice=%ld ", (long)__cpp_lib_is_constant_evaluated);
#else
    std::printf("ice=missing ");
#endif
#if defined(__has_include) && __has_include(<version>)
    std::printf("has_version=1 ");
#else
    std::printf("has_version=0 ");
#endif
    std::printf("\n");
    return 0;
}

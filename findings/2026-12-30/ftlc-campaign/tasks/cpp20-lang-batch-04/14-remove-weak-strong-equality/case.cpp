// P1959R0 Remove std::weak_equality and std::strong_equality
// C++20 final: only strong_ordering / weak_ordering / partial_ordering remain.
#include <cstdio>
#include <compare>
#ifdef __has_include
#  if __has_include(<compare>)
#    include <type_traits>
#  endif
#endif
template<class T> struct has_weak { static constexpr bool value = false; };
int main() {
    std::strong_ordering so = 1 <=> 2;
    std::weak_ordering wo = so;
    std::partial_ordering po = wo;
    printf("%d %d %d\n", so < 0, wo < 0, po < 0);
    return 0;
}

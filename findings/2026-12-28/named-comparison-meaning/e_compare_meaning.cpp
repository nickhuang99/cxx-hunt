#include <compare>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>

// Why do named comparison functions exist?  Four experiments showing what the
// two-state (bool / int) world loses and what the three-state types expose.

int main() {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double pnan = std::numeric_limits<double>::quiet_NaN();
    const double nnan = -pnan;

    std::cout << std::boolalpha;

    // E1. pointer strong_order: total order by address
    int a = 1, b = 2, c = 3;
    std::vector<int*> p{&c, &a, &b};
    std::ranges::sort(p, [](int* x, int* y) {
        return std::strong_order(x, y) == std::strong_ordering::less;
    });
    std::cout << "E1 pointers sorted by address, ascending: ";
    for (int* q : p) std::cout << (q == &a ? "a " : q == &b ? "b " : "c ");
    std::cout << "\n   strong_order(&a,&b) == " << (
        std::strong_order(&a, &b) == std::strong_ordering::less ? "less" : "greater")
              << "   (raw addresses: a=" << (void*)&a << " b=" << (void*)&b << ")\n";

    // E2. -0.0 vs +0.0: weak says equivalent, strong says less
    std::cout << "E2 weak_order(-0.0,+0.0)==eq   : "
              << (std::weak_order(-0.0, 0.0) == std::weak_ordering::equivalent) << '\n'
              << "   strong_order(-0.0,+0.0)==less: "
              << (std::strong_order(-0.0, 0.0) == std::strong_ordering::less) << '\n'
              << "   (old) -0.0 < +0.0 = " << (-0.0 < 0.0) << "  -0.0 == +0.0 = " << (-0.0 == 0.0) << '\n';

    // E3. NaN: two-state has no "unordered"; three-state does
    std::cout << "E3 nan==nan " << (nan == nan) << "  nan<1 " << (nan < 1.0) << "  1<nan " << (1.0 < nan) << '\n'
              << "   partial_order(1.0, nan)==unordered : "
              << (std::partial_order(1.0, nan) == std::partial_ordering::unordered) << '\n'
              << "   weak_order(pnan,1.0)==greater     : "
              << (std::weak_order(pnan, 1.0) == std::weak_ordering::greater) << '\n'
              << "   strong_order(nnan, 1.0)==less     : "
              << (std::strong_order(nnan, 1.0) == std::strong_ordering::less) << '\n';

    // E4 (my own): the C-style strcmp int has a sign, but the two-state bool has none:
    //     "ab" vs "ac" -> strcmp<0 ; "ac" vs "ab" -> strcmp>0 ; but (a<b) only says "< or not"
    std::cout << "E4 strcmp(\"ab\",\"ac\") = " << std::strcmp("ab", "ac")
              << "   strcmp(\"ac\",\"ab\") = " << std::strcmp("ac", "ab")
              << "   strcmp(\"ab\",\"ab\") = " << std::strcmp("ab", "ab") << '\n'
              << "   as bool (\"ab\"<\"ac\") = " << (std::strcmp("ab", "ac") < 0)
              << "  (\"ac\"<\"ab\") = " << (std::strcmp("ac", "ab") < 0)
              << "  (\"ab\"<\"ab\") = " << (std::strcmp("ab", "ab") < 0) << '\n';
    // E5 (my own): signed/unsigned pitfall of the two-state "<" with promotions
    unsigned int i = 1;
    std::cout << "E5 -1 < i (C promotion) : " << (-1 < i) << '\n'
              << "   three-way  -1 <=> i  : "
              << (std::strong_order(-1, 0) == std::strong_ordering::less) << " (same-type strong_order(-1,0))\n";

    // E6 (my own): the enum-ish "boundary" case: partial_ordering has FOUR values, not three
    std::cout << "E6 partial_ordering has unordered: "
              << (std::partial_ordering::unordered == 0) << " (unordered==0 is " << (std::partial_ordering::unordered == 0) << ")\n"
              << "   is unordered == less/greater? " << (std::partial_ordering::unordered == std::partial_ordering::less)
              << (std::partial_ordering::unordered == std::partial_ordering::greater) << '\n';
}

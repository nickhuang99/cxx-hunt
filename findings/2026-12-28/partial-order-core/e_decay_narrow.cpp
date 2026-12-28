#include <compare>
#include <iostream>
#include <type_traits>

int main() {
    std::cout << std::boolalpha;
    // 1) built-in <=> between int and double: usual arithmetic conversions
    //    (integral -> floating is the one narrowing conversion that is ALLOWED)
    std::cout << "1 <=> 1.0  is partial_ordering: "
              << std::is_same_v<decltype(1 <=> 1.0), std::partial_ordering> << '\n'
              << "1 <=> 1.0  == equivalent: "
              << ((1 <=> 1.0) == std::partial_ordering::equivalent) << '\n';

    // 2) precision trap: int -> double loses 1
    int big = 16777217;            // 2^24 + 1, not representable in double
    double d = 16777216.0;
    std::cout << "16777217 <=> 16777216.0: equivalent? "
              << ((big <=> d) == std::partial_ordering::equivalent)
              << "  less? " << ((big <=> d) == std::partial_ordering::less)
              << "  (double)big = " << (double)big << "  (big == d) = " << (big == d) << '\n';

    // 3) narrowing int -> char is NOT allowed (ill-formed in <=>)
    //    unsigned char c = 1;  c <=> 300;   // ill-formed: narrowing conversion
    //    compared with ==/</> which silently convert:
    unsigned char c = 1;
    std::cout << "(two-way) c == 1 is bool: " << std::is_same_v<decltype(c == 1), bool> << '\n';
    // (three-way) c <=> 1: is it strong_ordering?  c promotes to int, 1 is int -> yes
    std::cout << "c <=> 1     is strong_ordering: "
              << std::is_same_v<decltype(c <=> 1), std::strong_ordering> << '\n';
}

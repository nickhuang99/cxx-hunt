#include <compare>
#include <iostream>
#include <limits>
#include <type_traits>

template<class T> const char* cat(T v) {
    if constexpr (std::is_same_v<T, std::strong_ordering>)
        return v == 0 ? "equal" : (v < 0 ? "less" : "greater");
    else if constexpr (std::is_same_v<T, std::weak_ordering>)
        return v == 0 ? "equivalent" : (v < 0 ? "less" : "greater");
    else
        return v == 0 ? "equivalent" : (v < 0 ? "less" : (v > 0 ? "greater" : "unordered"));
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "int <=> double    type=partial_ordering: "
              << std::is_same_v<decltype(1 <=> 1.0), std::partial_ordering>
              << " value=" << cat(1 <=> 1.0) << '\n';
    int big = 16777217;             // 2^24+1: not representable as double
    double d = 16777216.0;
    std::cout << "16777217 <=> 16777216.0 = " << cat(big <=> d)
              << "   (double)big=" << (double)big << "  (big == d)=" << (big == d) << '\n';
    // narrowing integral -> integral is ILL-FORMED for <=> (but allowed for ==/<)
    unsigned char c = 1;
    std::cout << "c <=> 1 type=" << std::is_same_v<decltype(c <=> 1), std::strong_ordering>
              << " value=" << cat(c <=> 1) << '\n';
    // int -> double is the one narrowing conversion that <=> DOES allow
    std::cout << "long long <=> double  type=partial_ordering: "
              << std::is_same_v<decltype(1LL <=> 1.0), std::partial_ordering> << '\n';
    // float <=> float -> partial_ordering (NaN!)
    float nan = std::numeric_limits<float>::quiet_NaN();
    std::cout << "nan <=> 1.0f = " << cat(nan <=> 1.0f) << '\n';
}

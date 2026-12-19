// cppreference / w/cpp/utility/compare/strong_order — Example (draft, cxx-hunt agent)
// Design purpose: total order for floating point (handles NaN), unlike <.
#include <cmath>
#include <compare>
#include <iostream>
#include <limits>

int main()
{
    double nan = std::numeric_limits<double>::quiet_NaN();
    std::cout << std::boolalpha;
    std::cout << "(nan < 1.0) = " << (nan < 1.0) << '\n';                     // false
    std::strong_ordering o = std::compare_strong_order_fallback(nan, 1.0);
    std::cout << "(nan < 1.0 by fallback) = " << (o < 0);                     // plain fallback uses < : false
    std::cout << "  (compare_strong_order_fallback(double) uses operator<)\n";
    std::cout << "(1.0 < 2.0 by fallback) = " << (std::compare_strong_order_fallback(1.0, 2.0) < 0) << '\n';
}

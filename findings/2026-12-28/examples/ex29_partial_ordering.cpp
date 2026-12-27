#include <compare>
#include <iostream>

int main()
{
    // partial_ordering has three outcomes plus unordered
    std::partial_ordering lo = 0.0 <=> 1.0;
    std::partial_ordering un = 0.0 / 0.0 <=> 1.0;   // NaN is unordered
    std::cout << std::boolalpha
              << "0.0 <=> 1.0  == less      : " << (lo == std::partial_ordering::less) << '\n'
              << "NaN <=> 1.0  == unordered : " << (un == std::partial_ordering::unordered) << '\n'
              << "(lo < 0) = " << (lo < 0) << '\n'
              << "(un < 0) = " << (un < 0) << '\n'     // false: unordered is not < 0
              << "lo == un  = " << (lo == un) << '\n';
}

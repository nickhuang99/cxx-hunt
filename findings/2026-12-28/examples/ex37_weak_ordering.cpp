#include <compare>
#include <iostream>

int main()
{
    // weak_ordering has three values: less / equivalent / greater
    const std::weak_ordering lo = std::weak_ordering::less;
    const std::weak_ordering eq = std::weak_ordering::equivalent;
    const std::weak_ordering hi = std::weak_ordering::greater;
    std::cout << std::boolalpha
              << "(1 <=> 2) == weak_ordering::less        : " << ((1 <=> 2) == lo) << '\n'
              << "(2 <=> 2) == weak_ordering::equivalent  : " << ((2 <=> 2) == eq) << '\n'
              << "(3 <=> 2) == weak_ordering::greater     : " << ((3 <=> 2) == hi) << '\n'
              << "weak_ordering::equivalent == partial_ordering::equivalent : "
              << (std::partial_ordering(eq) == std::partial_ordering::equivalent) << '\n';
}

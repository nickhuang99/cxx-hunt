#include <compare>
#include <iostream>

int main()
{
    // partial_order: like weak_order, but also has the "unordered" outcome
    std::cout << std::boolalpha
              << "partial_order(1, 2) == less              : "
              << (std::partial_order(1, 2) == std::partial_ordering::less) << '\n'
              << "partial_order(2, 2) == equivalent         : "
              << (std::partial_order(2, 2) == std::partial_ordering::equivalent) << '\n'
              << "partial_order(NaN, 1.0) == unordered      : "
              << (std::partial_order(0.0 / 0.0, 1.0) == std::partial_ordering::unordered) << '\n'
              << "weak_order(NaN, 1.0) == less (no unordered): "
              << (std::weak_order(0.0 / 0.0, 1.0) == std::weak_ordering::less) << '\n';
}

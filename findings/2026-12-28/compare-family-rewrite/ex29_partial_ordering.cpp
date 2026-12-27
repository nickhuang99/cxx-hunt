#include <compare>
#include <iostream>
#include <vector>
#include <algorithm>

// partial_ordering has FOUR values: less, equivalent, greater, unordered.
// The counter-example it protects against: an old bool-based comparator
// makes "incomparable" look like "false", and std::sort then happily
// produces a "sorted" sequence with NaN in the middle.

int main()
{
    const double nan = 0.0 / 0.0;

    // (a) counter-example: bool comparison hides unordered
    std::vector<double> v{3.0, nan, 1.0, 2.0, 0.5};
    std::sort(v.begin(), v.end(), [](double a, double b) { return a < b; });
    std::cout << "bool sort  is_sorted = "
              << std::is_sorted(v.begin(), v.end(), [](double a, double b) { return a < b; })
              << "  values:";
    for (double x : v) std::cout << ' ' << x;
    std::cout << '\n';

    // (b) the three-state answer
    const std::partial_ordering lo = std::partial_order(0.0, 1.0);
    const std::partial_ordering un = std::partial_order(1.0, nan);
    std::cout << std::boolalpha
              << "partial_order(0.0, 1.0) == less      : " << (lo == std::partial_ordering::less) << '\n'
              << "partial_order(1.0, NaN) == unordered : " << (un == std::partial_ordering::unordered) << '\n'
              << "(un < 0) = " << (un < 0) << "   (lo < 0) = " << (lo < 0) << '\n';

    // (c) partial_ordering -> three named predicates: all false for unordered
    std::cout << "is_lt / is_eq / is_gt (unordered)    : "
              << std::is_lt(un) << std::is_eq(un) << std::is_gt(un) << '\n'
              << "is_lt / is_eq / is_gt (less)         : "
              << std::is_lt(lo) << std::is_eq(lo) << std::is_gt(lo) << '\n';
}

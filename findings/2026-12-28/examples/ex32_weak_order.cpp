#include <compare>
#include <iostream>
#include <limits>

// weak_order vs strong_order vs partial_order for floating point.
// The three CPOs do NOT agree on NaN / -0.0:
//   partial_order(1.0, NaN) is unordered
//   weak_order(NaN, 1.0)    is GREATER (NaN has an equivalence class [cmp.alg]/2.3)
//   strong_order(-0.0, +0.0) is less  (total order over IEEE values)
//   weak_order(-0.0, +0.0)   is equivalent
// The counter-example these protect against: treating all NaNs and signed
// zeroes as "equal" or as "incomparable" in the same way.

int main()
{
    const double nnan = 0.0 / 0.0;                 // negative NaN on x86
    const double pnan = std::numeric_limits<double>::quiet_NaN();  // positive NaN

    std::cout << std::boolalpha
              << "weak_order(pnan, 1.0) == greater    : "
              << (std::weak_order(pnan, 1.0) == std::weak_ordering::greater) << '\n'
              << "weak_order(1.0, pnan) == less       : "
              << (std::weak_order(1.0, pnan) == std::weak_ordering::less) << '\n'
              << "weak_order(-0.0, +0.0) == equivalent: "
              << (std::weak_order(-0.0, 0.0) == std::weak_ordering::equivalent) << '\n'
              << "strong_order(-0.0, +0.0) == less   : "
              << (std::strong_order(-0.0, 0.0) == std::strong_ordering::less) << '\n'
              << "strong_order(nnan, nnan) == equivalent: "
              << (std::strong_order(nnan, nnan) == std::strong_ordering::equivalent) << '\n'
              << "partial_order(1.0, nnan) == unordered: "
              << (std::partial_order(1.0, nnan) == std::partial_ordering::unordered) << '\n';

    // (compile-time counter-example, commented out on purpose)
    // If SixWay (six operators, no <=>) is passed to weak_order:
    //   std::weak_order(SixWay{1}, SixWay{2});
    // GCC 16.2 rejects it at compile time:
    //   error: no match for call to '(const std::__compare::_Weak_order) (SixWay, SixWay)'
    //   note: constraints not satisfied
    // -- six-way operators do not make a type "weakly ordered" in C++20;
    //    only operator<=> (or an explicit compare_weak_order_fallback) does.
}

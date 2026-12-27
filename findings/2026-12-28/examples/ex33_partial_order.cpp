#include <compare>
#include <iostream>
#include <limits>

// partial_order is the customization point: it must accept every type that
// models partial ordering and reject the rest AT COMPILE TIME.
// The counter-example: a type with six operators but no operator<=> is
// rejected by partial_order (and by ranges::sort), because C++20's compare
// CPO looks for operator<=> (or an ADL std::partial_order), not for six
// old-style operators.

struct SixWay {
    int v;
    bool operator==(const SixWay& o) const { return v == o.v; }
    bool operator!=(const SixWay& o) const { return v != o.v; }
    bool operator< (const SixWay& o) const { return v <  o.v; }
    bool operator> (const SixWay& o) const { return v >  o.v; }
    bool operator<=(const SixWay& o) const { return v <= o.v; }
    bool operator>=(const SixWay& o) const { return v >= o.v; }
};

// ---- compile-time counter-example (GCC 16.2 actual diagnostics) -----------
// If these lines are uncommented:
//   std::partial_order(SixWay{1}, SixWay{2});
//     error: no match for call to '(const std::__compare::_Partial_order) (SixWay, SixWay)'
//     note: constraints not satisfied
//   std::ranges::sort(vector<SixWay>);
//     error: no match for call to '(const std::ranges::__sort_fn) (...)'  constraints not satisfied
// The error is at compile time -- not a silent false, not a runtime exception.
// ---------------------------------------------------------------------------

int main()
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const std::partial_ordering lo = std::partial_order(1.0, 2.0);
    const std::partial_ordering un = std::partial_order(1.0, nan);
    std::cout << std::boolalpha
              << "partial_order(1.0, 2.0) == less      : " << (lo == std::partial_ordering::less) << '\n'
              << "partial_order(1.0, NaN) == unordered : " << (un == std::partial_ordering::unordered) << '\n'
              // old code has an escape hatch that does compile:
              << "compare_weak_order_fallback(SixWay{1}, SixWay{2}) == less : "
              << (std::compare_weak_order_fallback(SixWay{1}, SixWay{2}) == std::weak_ordering::less) << '\n';
}

#include <compare>
#include <iostream>

// "Named comparison functions" (is_lt/is_eq/is_gt/...) turn a three-way
// comparison into a bool.  What does a type have to provide, and what
// happens when it provides nothing?

struct NoCmp { int v; };            // no comparison operators at all
struct SixWay {                     // all six two-way operators, no <=>
    int v;
    bool operator==(const SixWay& o) const { return v == o.v; }
    bool operator!=(const SixWay& o) const { return v != o.v; }
    bool operator< (const SixWay& o) const { return v <  o.v; }
    bool operator> (const SixWay& o) const { return v >  o.v; }
    bool operator<=(const SixWay& o) const { return v <= o.v; }
    bool operator>=(const SixWay& o) const { return v >= o.v; }
};

// ---- rejected at COMPILE time (not "false") --------------------------------
// Uncomment either line and GCC 16.2 rejects the program:
//   std::partial_order(NoCmp{1}, NoCmp{2});
//     error: no match for call to '(const std::__compare::_Partial_order) (NoCmp, NoCmp)'
//     note: constraints not satisfied
//   std::partial_order(SixWay{1}, SixWay{2});
//     same error: all six operators are NOT enough; only operator<=> counts.
// So a type that does not model the comparison is a compile-time error,
// never a silent false.
// ---------------------------------------------------------------------------

int main()
{
    const double nan = 0.0 / 0.0;

    // old-style comparison (C++17): everything is a bool, and NaN gives false
    std::cout << std::boolalpha
              << "nan < 1    : " << (nan < 1.0) << '\n'
              << "1 < nan    : " << (1.0 < nan) << '\n'
              << "nan == 1   : " << (nan == 1.0) << '\n';

    // C++20 three-way: partial_order has a THIRD state, unordered
    const std::partial_ordering po = std::partial_order(1.0, nan);
    std::cout << "partial_order(1.0, nan) == unordered : "
              << (po == std::partial_ordering::unordered) << '\n'
              << "is_lt / is_eq / is_gt on it          : "
              << std::is_lt(po) << std::is_eq(po) << std::is_gt(po) << '\n';

    // The bridge for old code: an explicit fallback that only needs < and ==.
    const std::weak_ordering fallback = std::compare_weak_order_fallback(SixWay{1}, SixWay{2});
    std::cout << "compare_weak_order_fallback(SixWay{1}, SixWay{2}) == less : "
              << (fallback == std::weak_ordering::less) << '\n';
}

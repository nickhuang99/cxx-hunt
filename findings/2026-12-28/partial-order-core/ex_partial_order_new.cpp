#include <compare>
#include <iostream>
#include <limits>
#include <type_traits>

struct Base    { int v; std::strong_ordering operator<=>(const Base& o) const { return v <=> o.v; }
                 bool operator==(const Base& o) const { return v == o.v; } };
struct Derived : Base { };

template<class T, class U> concept partial_orderable = requires(T a, U b) { std::partial_order(a, b); };
template<class T, class U> concept same_three_way = requires(T a, U b) { a <=> b; };

int main()
{
    // 1) NaN: two-way < cannot tell "greater" from "unordered"; partial_order can.
    const double nan = std::numeric_limits<double>::quiet_NaN();
    std::cout << std::boolalpha
              << "nan < 1.0 : " << (nan < 1.0) << "   1.0 < nan : " << (1.0 < nan) << '\n'
              << "partial_order(nan, 1.0) == unordered : "
              << (std::partial_order(nan, 1.0) == std::partial_ordering::unordered) << '\n';

    // 2) int vs float uses the BUILT-IN <=> (usual arithmetic conversions; int -> float
    //    is the one narrowing conversion it allows), so 16777217 rounds to 16777216.0f
    int big = 16777217;
    float f = 16777216.0f;
    std::cout << "big <=> f == 0 : " << ((big <=> f) == 0) << '\n';

    // 3) but the partial_order CPO needs EQUAL decayed types: int vs float is ill-formed
    std::cout << "partial_order(big, f) well-formed : "
              << partial_orderable<int, float> << '\n'
              << "big <=> f is partial_ordering     : "
              << std::is_same_v<decltype(big <=> f), std::partial_ordering> << '\n';

    // 4) derived-to-base: operator<=> accepts Derived vs Base, but the
    //    partial_order CPO requires equal decayed types
    Derived d; Base b;
    std::cout << "d <=> b well-formed : " << same_three_way<Derived, Base> << '\n'
              << "partial_order(d, b) well-formed : " << partial_orderable<Derived, Base> << '\n';
}

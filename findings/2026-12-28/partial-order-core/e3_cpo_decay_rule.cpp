// THE tricky corner nick asks about: [cmp.alg] says "if the DECAYED types of E and F differ,
// xxx_order(E,F) is ill-formed" -- even when E <=> F itself is well-formed via a base-class conversion.
#include <compare>
#include <iostream>
#include <type_traits>

struct Base    { int v; std::strong_ordering operator<=>(const Base& o) const { return v <=> o.v; }
                 bool operator==(const Base& o) const { return v == o.v; } };
struct Derived : Base { };

template<class T, class U> concept cpo_strong = requires(T a, U b) { std::strong_order(a, b); };
template<class T, class U> concept cpo_weak   = requires(T a, U b) { std::weak_order(a, b); };
template<class T, class U> concept cpo_part   = requires(T a, U b) { std::partial_order(a, b); };
template<class T, class U> concept cpo_fb_w   = requires(T a, U b) { std::compare_weak_order_fallback(a, b); };
template<class T, class U> concept threeway   = requires(T a, U b) { std::compare_three_way{}(a, b); };
template<class T, class U> concept cpo_fb_s   = requires(T a, U b) { std::compare_strong_order_fallback(a, b); };
template<class T, class U> concept cpo_fb_p   = requires(T a, U b) { std::compare_partial_order_fallback(a, b); };
template<class T, class U> concept raw_threeway = requires(T a, U b) { a <=> b; };

int main() {
    std::cout << std::boolalpha;
    Derived d; Base b;
    std::cout << "d <=> b well-formed (raw operator)     : " << raw_threeway<Derived, Base> << '\n'
              << "std::compare_three_way{}(d, b)         : " << threeway<Derived, Base> << '\n'
              << "three_way_comparable_with<Derived,Base>: " << std::three_way_comparable_with<Derived, Base> << '\n'
              << "--- the CPOs demand EQUAL decayed types ([cmp.alg] 1.1/2.1/3.1):\n"
              << "std::strong_order(d, b)                : " << cpo_strong<Derived, Base> << '\n'
              << "std::weak_order(d, b)                  : " << cpo_weak<Derived, Base> << '\n'
              << "std::partial_order(d, b)               : " << cpo_part<Derived, Base> << '\n'
              << "compare_weak_order_fallback(d, b)      : " << cpo_fb_w<Derived, Base> << '\n'
              << "--- same-type (Base, Base) works:\n"
              << "std::weak_order(b, b)                  : " << cpo_weak<Base, Base> << '\n';
    // and the explicit fallback for Derived vs Base also requires equal decayed types
    std::cout << "compare_strong_order_fallback(d, b)    : " << cpo_fb_s<Derived, Base> << '\n'
              << "compare_partial_order_fallback(d, b)   : " << cpo_fb_p<Derived, Base> << '\n';
}

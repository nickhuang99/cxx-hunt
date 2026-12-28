// Base/derived + decay_t: what the compare CPOs look at.
#include <compare>
#include <iostream>
#include <type_traits>

struct Base { int v; std::strong_ordering operator<=>(const Base& o) const { return v <=> o.v; }
              bool operator==(const Base& o) const { return v == o.v; } };
struct Derived : Base { };
template<class T, class U> concept can_weak = requires(T a, U b) { std::weak_order(a, b); };
struct Unrelated { int v; std::strong_ordering operator<=>(const Unrelated& o) const { return v <=> o.v; }
                   bool operator==(const Unrelated& o) const { return v == o.v; } };

int main() {
    std::cout << std::boolalpha;
    Derived d; Base& bref = d;
    // decay_t strips references and cv: derived& -> Derived, base& -> Base
    std::cout << "decay<Derived&>      == Derived       : " << std::is_same_v<std::decay_t<Derived&>, Derived> << '\n'
              << "decay<const Base&>   == Base          : " << std::is_same_v<std::decay_t<const Base&>, Base> << '\n';
    // <=> between Derived and Base: built-in operators do NOT use derived-to-base here
    // for the CPO compare_three_way: it calls a <=> b, which finds Base::operator<=>
    // via derived-to-base conversion on the left operand.
    std::cout << "three_way_comparable<Derived>        : " << std::three_way_comparable<Derived> << '\n'
              << "three_way_comparable<Base>           : " << std::three_way_comparable<Base> << '\n'
              << "three_way_comparable_with<Derived,Base>: " << std::three_way_comparable_with<Derived, Base> << '\n'
              << "can_weak<Derived,Base> (probe CPO)   : " << can_weak<Derived, Base> << '\n'
              << "can_weak<Base,Base>                  : " << can_weak<Base, Base> << '\n'
              << "three_way_comparable_with<Base,Unrelated>: " << std::three_way_comparable_with<Base, Unrelated> << '\n';
    // <=> on Derived directly: synthesized from Base's operator<=>?
    std::cout << "Derived{} <=> Derived{} type=strong_ordering: "
              << std::is_same_v<decltype(d <=> d), std::strong_ordering> << '\n';
    // [expr.spaceship] pointer/array conversion is one of the built-in <=> cases
    int arr[2] = {1,2}; int* p = arr;
    std::cout << "int* <=> int* strong_ordering: " << std::is_same_v<decltype(p <=> p), std::strong_ordering> << '\n';
}

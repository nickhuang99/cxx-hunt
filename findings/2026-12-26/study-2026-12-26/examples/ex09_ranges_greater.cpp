#include <concepts>
#include <functional>
#include <iostream>
#include <string>

// only operator> is not enough: totally_ordered_with is not satisfied
struct OnlyGreater {
    int v;
    bool operator>(const OnlyGreater& o) const { return v > o.v; }
};

// all six relational operators: ranges::greater accepts it
struct SixWay {
    int v;
    bool operator==(const SixWay& o) const { return v == o.v; }
    bool operator!=(const SixWay& o) const { return v != o.v; }
    bool operator<(const SixWay& o) const  { return v < o.v; }
    bool operator>(const SixWay& o) const  { return v > o.v; }
    bool operator<=(const SixWay& o) const { return v <= o.v; }
    bool operator>=(const SixWay& o) const { return v >= o.v; }
};

// derived/base: common_reference exists but totally_ordered_with is false
struct Base {
    int v;
    bool operator==(const Base& o) const { return v == o.v; }
    bool operator<(const Base& o) const { return v < o.v; }
};
struct Derived : Base {};

int main()
{
    std::ranges::greater greater;
    std::cout << std::boolalpha
              << "greater(2, 1)                      = " << greater(2, 1) << '\n'
              << "greater(1, 1)                      = " << greater(1, 1) << '\n'
              << "greater(std::string{\"b\"}, \"a\")     = " << greater(std::string{"b"}, "a") << '\n'
              << "greater(2, 1.5)                    = " << greater(2, 1.5) << '\n'
              << "greater(SixWay{3}, SixWay{2})      = " << greater(SixWay{3}, SixWay{2}) << '\n'
              << "is_invocable<int, std::string>     = " << std::is_invocable_v<std::ranges::greater, int, std::string> << '\n'
              << "is_invocable<OnlyGreater,OnlyGreater> = " << std::is_invocable_v<std::ranges::greater, OnlyGreater, OnlyGreater> << '\n'
              << "is_invocable<Derived, Base>        = " << std::is_invocable_v<std::ranges::greater, Derived, Base> << '\n'
              << "totally_ordered_with<Derived, Base>= " << std::totally_ordered_with<Derived, Base> << '\n'
              << "common_reference_with<Derived,Base>= " << std::common_reference_with<Derived, Base> << '\n';
}

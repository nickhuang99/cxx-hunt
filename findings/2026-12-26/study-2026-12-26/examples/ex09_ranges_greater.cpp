#include <concepts>
#include <functional>
#include <iostream>
#include <string>

// A type that implements all six relational operators models total order,
// so ranges::greater accepts it.
struct SixWay {
    int v;
    bool operator==(const SixWay& o) const { return v == o.v; }
    bool operator!=(const SixWay& o) const { return v != o.v; }
    bool operator<(const SixWay& o) const  { return v < o.v; }
    bool operator>(const SixWay& o) const  { return v > o.v; }
    bool operator<=(const SixWay& o) const { return v <= o.v; }
    bool operator>=(const SixWay& o) const { return v >= o.v; }
};

// Inherits the six operators from SixWay: also totally ordered, and
// comparable with SixWay itself.
struct DerivedSix : SixWay {};

// Only operator>: not enough for totally_ordered_with.
struct OnlyGreater {
    int v;
    bool operator>(const OnlyGreater& o) const { return v > o.v; }
};

int main()
{
    std::ranges::greater greater;
    std::cout << std::boolalpha
              << "greater(2, 1)                          = " << greater(2, 1) << '\n'
              << "greater(2, 1.5)                        = " << greater(2, 1.5) << '\n'   // int vs double
              << "greater(SixWay{3}, SixWay{2})          = " << greater(SixWay{3}, SixWay{2}) << '\n'
              << "greater(DerivedSix{3}, DerivedSix{2})  = " << greater(DerivedSix{3}, DerivedSix{2}) << '\n'
              << "greater(DerivedSix{3}, SixWay{2})      = " << greater(DerivedSix{3}, SixWay{2}) << '\n'
              << "is_invocable<OnlyGreater, OnlyGreater> = "
              << std::is_invocable_v<std::ranges::greater, OnlyGreater, OnlyGreater> << '\n'
              << "is_invocable<int, std::string>         = "
              << std::is_invocable_v<std::ranges::greater, int, std::string> << '\n';
}

// Four kinds of pre-C++20 types, and what the compare CPOs / fallbacks see.
// Q: is compare_*_order_fallback a "legacy C compatibility exit"?
// A: it is an EXPLICIT bridge for pre-C++20 operator==/operator< types, and the
//    name you choose states which ordering you ASSERT they implement.
#include <compare>
#include <iostream>
#include <type_traits>

// 1) Legacy: only == and < (what C++98..C++17 code has)
struct Legacy { int v; };
bool operator==(const Legacy& a, const Legacy& b) { return a.v == b.v; }
bool operator<(const Legacy& a, const Legacy& b) { return a.v < b.v; }

// 2) SixWay: all six relational operators, no <=> (hand-written C++17 style)
struct SixWay { int v; };
bool operator==(const SixWay& a, const SixWay& b) { return a.v == b.v; }
bool operator!=(const SixWay& a, const SixWay& b) { return a.v != b.v; }
bool operator<(const SixWay& a, const SixWay& b) { return a.v < b.v; }
bool operator>(const SixWay& a, const SixWay& b) { return a.v > b.v; }
bool operator<=(const SixWay& a, const SixWay& b) { return a.v <= b.v; }
bool operator>=(const SixWay& a, const SixWay& b) { return a.v >= b.v; }

// 3) OnlyEq: only ==
struct OnlyEq { int v; };
bool operator==(const OnlyEq& a, const OnlyEq& b) { return a.v == b.v; }

// 4) PartialOnly: == and < implement only a PARTIAL order (e.g. product order on pairs).
//    a < b iff both coordinates <= and at least one <; incomparable pairs exist.
struct P2 { int x, y; };
bool operator==(const P2& a, const P2& b) { return a.x == b.x && a.y == b.y; }
bool operator<(const P2& a, const P2& b) { return a.x <= b.x && a.y <= b.y && a != b; }

template<class T> constexpr bool has_weak_order = requires(T a, T b) { std::weak_order(a, b); };
template<class T> constexpr bool has_weak_fb    = requires(T a, T b) { std::compare_weak_order_fallback(a, b); };
template<class T> constexpr bool has_partial_fb = requires(T a, T b) { std::compare_partial_order_fallback(a, b); };
template<class T> constexpr bool has_strong_fb  = requires(T a, T b) { std::compare_strong_order_fallback(a, b); };
template<class T> constexpr bool has_three_way  = std::three_way_comparable<T>;

template<class T> void probe(const char* name) {
    std::cout << name
              << ": weak_order=" << has_weak_order<T>
              << " weak_fb=" << has_weak_fb<T>
              << " strong_fb=" << has_strong_fb<T>
              << " partial_fb=" << has_partial_fb<T>
              << " three_way_comparable=" << has_three_way<T> << '\n';
}

int main() {
    std::cout << std::boolalpha;
    probe<Legacy>("Legacy   (==,<)        ");
    probe<SixWay>("SixWay   (6 ops)       ");
    probe<OnlyEq>("OnlyEq   (==)          ");
    probe<P2>    ("PartialOnly(==,< partial)");

    // The unsound corner P0863R1 is about: fallbacks do not check semantics.
    P2 a{1, 2}, b{2, 2};
    std::cout << "\nP2{1,2} vs P2{2,2}:  a<b=" << (a < b)
              << "  b<a=" << (b < a) << "  a==b=" << (a == b) << "\n"
              << "  partial_order_fallback(a,b) = " << [&] {
                     auto c = std::compare_partial_order_fallback(a, b);
                     return c == std::partial_ordering::less ? "less"
                          : c == std::partial_ordering::greater ? "greater"
                          : c == std::partial_ordering::equivalent ? "equivalent" : "unordered"; }() << '\n';
    std::cout << "  weak_order_fallback(a,b)    = " << [&] {
                     auto c = std::compare_weak_order_fallback(a, b);
                     return c == std::weak_ordering::less ? "less"
                          : c == std::weak_ordering::greater ? "greater" : "equivalent"; }() << '\n';
    // incomparable pair: (1,5) and (5,1)
    P2 p{1, 5}, q{5, 1};
    std::cout << "\nP2{1,5} vs P2{5,1}: a<b=" << (p < q) << " b<a=" << (q < p) << " a==b=" << (p == q) << '\n'
              << "  partial_order_fallback = " << [&] {
                     auto c = std::compare_partial_order_fallback(p, q);
                     return c == std::partial_ordering::less ? "less"
                          : c == std::partial_ordering::greater ? "greater"
                          : c == std::partial_ordering::equivalent ? "equivalent" : "unordered"; }() << '\n'
              << "  weak_order_fallback    = " << [&] {
                     auto c = std::compare_weak_order_fallback(p, q);
                     return c == std::weak_ordering::less ? "less"
                          : c == std::weak_ordering::greater ? "greater" : "equivalent"; }() << '\n'
              << "  strong_order_fallback  = " << [&] {
                     auto c = std::compare_strong_order_fallback(p, q);
                     return c == std::strong_ordering::less ? "less"
                          : c == std::strong_ordering::greater ? "greater" : "equal"; }() << '\n';

    // Legacy fallback really works
    Legacy l1{1}, l2{2};
    std::cout << "\nLegacy weak_order_fallback(1,2) = "
              << (std::compare_weak_order_fallback(l1, l2) == std::weak_ordering::less ? "less" : "other") << '\n';
}

// P0732R2 Class types in Non-type template parameters (C++20)
// [why] Allows class types with a constexpr structural-equality operator to be
// used as non-type template parameters (partial in gcc/clang; full C++20).
#include <cstdio>

struct Point {
    int x, y;
    constexpr bool operator==(const Point&) const = default;
};
template <Point P>
struct Shifter {
    static constexpr int value = P.x * 10 + P.y;
};
// array member class type as NTTP (structural type)
struct Arr { int a[2]; constexpr bool operator==(const Arr&) const = default; };
template <Arr A> constexpr int arr0 = A.a[0] + A.a[1];

// nullptr pointer as NTTP + class NTTP using a constexpr conversion
struct Wrap { Point p; constexpr bool operator==(const Wrap&) const = default; };
template <Wrap W> constexpr int wval = W.p.x + W.p.y;

int main() {
    std::printf("%d %d %d\n", Shifter<Point{3, 4}>::value, arr0<Arr{{5, 6}}>,
                              wval<Wrap{Point{1, 2}}>);
    return 0;
}

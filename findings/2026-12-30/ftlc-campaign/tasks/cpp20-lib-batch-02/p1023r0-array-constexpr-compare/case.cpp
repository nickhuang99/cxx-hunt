#include <array>
#include <iostream>

constexpr std::array<int,3> a{1,2,3};
constexpr std::array<int,3> b{1,2,4};
constexpr std::array<int,3> c{1,2,3};

static_assert(a == c);
static_assert(!(a == b));
static_assert(a < b);
static_assert(a != b);
static_assert(!(b < a));
static_assert(b > a);
static_assert(a <= c && c >= a);

int main() {
    std::cout << (a == b) << (a < b) << (b < a) << (a != c) << "\n";
    return 0;
}

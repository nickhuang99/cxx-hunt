#include <concepts>
#include <type_traits>
#include <string>
#include <iostream>

static_assert(std::same_as<int, int> && !std::same_as<int, long>);
static_assert(std::integral<int> && !std::integral<double>);
static_assert(std::signed_integral<int> && !std::signed_integral<unsigned>);
static_assert(std::floating_point<float> && std::unsigned_integral<unsigned>);
struct B { virtual ~B() = default; };
struct D : B {};
struct Other {};
static_assert(std::derived_from<D, B> && !std::derived_from<B, D>);
static_assert(std::convertible_to<int, long> && !std::convertible_to<int, std::string>);
static_assert(std::assignable_from<int&, int>);
static_assert(std::swappable<int> && std::equality_comparable<int>);
static_assert(std::totally_ordered<int> && !std::totally_ordered<Other>);
static_assert(std::regular<int> && std::semiregular<std::string> && !std::regular<Other>);
static_assert(std::invocable<decltype([](int){ return 0; }), int>);

template <std::integral T>
constexpr T twice(T x) { return x + x; }

int main() {
    std::cout << twice(21) << " " << twice(2u) << "\n";
#ifdef __cpp_lib_concepts
    std::cout << __cpp_lib_concepts << "\n";
#else
    std::cout << "no_macro\n";
#endif
    return 0;
}

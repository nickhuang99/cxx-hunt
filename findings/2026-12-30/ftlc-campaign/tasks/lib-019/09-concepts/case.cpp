#include <concepts>
#include <functional>
#include <type_traits>
#include <cstdio>
template<class T> concept Number = std::integral<T> && !std::same_as<std::remove_cv_t<T>, bool>;
template<Number T> T twice(T v) { return v + v; }
struct Base {};
struct Der : Base {};
struct S { int v; bool operator==(const S&) const = default; };
auto cmp = [](int a, int b) { return a < b; };
auto pred = [](int a) { return a > 0; };
static_assert(std::regular<S>);
static_assert(std::semiregular<S>);
static_assert(std::copyable<int> && std::movable<int>);
static_assert(std::derived_from<Der, Base> && !std::derived_from<Base, Der>);
static_assert(std::convertible_to<int, long> && !std::convertible_to<long, int&>);
static_assert(std::common_reference_with<int&, int&>);
static_assert(std::assignable_from<int&, int>);
static_assert(std::swappable<int> && std::swappable_with<int&, int&>);
static_assert(std::invocable<decltype(cmp), int, int>);
static_assert(std::predicate<decltype(pred), int>);
static_assert(std::relation<decltype(cmp), int, int>);
static_assert(std::strict_weak_order<decltype(cmp), int, int>);
static_assert(std::equivalence_relation<std::equal_to<>, int, int>);
int main() {
  printf("%d %d %d %d\n", twice(21), (int)std::signed_integral<long>,
         (int)std::unsigned_integral<int>, (int)std::derived_from<Der, Base>);
}

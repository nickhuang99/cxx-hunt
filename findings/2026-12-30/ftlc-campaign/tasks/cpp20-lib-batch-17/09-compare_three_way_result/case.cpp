// std::compare_three_way_result / compare_three_way_result_t (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
#include <type_traits>
#include <string>
struct W { int v; std::weak_ordering operator<=>(const W& o) const { return v <=> o.v; } };
struct P { double v; std::partial_ordering operator<=>(const P& o) const { return v <=> o.v; } };
struct No {}; // no <=> -> no result type
static_assert(std::is_same_v<std::compare_three_way_result_t<int, int>, std::strong_ordering>);
static_assert(std::is_same_v<std::compare_three_way_result_t<std::string>, std::strong_ordering>);
static_assert(std::is_same_v<std::compare_three_way_result_t<int&, const int&>, std::strong_ordering>);
static_assert(std::is_same_v<std::compare_three_way_result_t<W>, std::weak_ordering>);
static_assert(std::is_same_v<std::compare_three_way_result_t<P>, std::partial_ordering>);
// No has no <=> : std::compare_three_way_result<No> has NO member type (SFINAE-friendly)
template <class T, class = void> struct has_type : std::false_type {};
template <class T> struct has_type<T, std::void_t<typename T::type>> : std::true_type {};
static_assert(!has_type<std::compare_three_way_result<No>>::value);
int main() {
  std::cout << "int=" << std::is_same_v<std::compare_three_way_result_t<int>, std::strong_ordering>
            << " str=" << std::is_same_v<std::compare_three_way_result_t<std::string>, std::strong_ordering>
            << " W=" << std::is_same_v<std::compare_three_way_result_t<W>, std::weak_ordering>
            << " P=" << std::is_same_v<std::compare_three_way_result_t<P>, std::partial_ordering>
            << " no=" << !has_type<std::compare_three_way_result<No>>::value << "\n";
  return 0;
}

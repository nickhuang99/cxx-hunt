// N3421 std::greater_equal (C++14): typed + transparent specialization
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::greater_equal<> >::value, "greater_equal<> transparent");
  static_assert(!has_it<std::greater_equal<int> >::value, "greater_equal<int> not transparent");
  std::printf("i=%d %d\n", std::greater_equal<int>()(4, 4), std::greater_equal<int>()(3, 4));
  std::printf("mix=%d %d\n", std::greater_equal<>()(2.5, 2), std::greater_equal<>()(1, 2.5));
  constexpr bool c = std::greater_equal<int>{}(5, 5);
  static_assert(c, "constexpr greater_equal<int>");
  return 0;
}

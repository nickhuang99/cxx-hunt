// N3421 std::greater (C++14): typed + transparent specialization
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::greater<> >::value, "greater<> transparent");
  static_assert(!has_it<std::greater<int> >::value, "greater<int> not transparent");
  std::printf("i=%d %d\n", std::greater<int>()(4, 3), std::greater<int>()(3, 4));
  std::printf("mix=%d %d\n", std::greater<>()(2.5, 2), std::greater<>()(1, 2.5));
  constexpr bool c = std::greater<int>{}(5, 2);
  static_assert(c, "constexpr greater<int>");
  return 0;
}

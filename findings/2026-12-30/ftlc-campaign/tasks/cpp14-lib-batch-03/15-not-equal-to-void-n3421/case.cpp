// N3421 std::not_equal_to (C++14): typed + transparent specialization
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::not_equal_to<> >::value, "not_equal_to<> transparent");
  static_assert(!has_it<std::not_equal_to<int> >::value, "not_equal_to<int> not transparent");
  std::printf("i=%d %d\n", std::not_equal_to<int>()(3, 4), std::not_equal_to<int>()(3, 3));
  std::printf("mix=%d %d\n", std::not_equal_to<>()(1, 1.0), std::not_equal_to<>()(1, 2.5));
  constexpr bool c = std::not_equal_to<int>{}(2, 3);
  static_assert(c, "constexpr not_equal_to<int>");
  return 0;
}

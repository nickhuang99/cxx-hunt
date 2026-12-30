// N3421 std::equal_to (C++14): typed equal_to<int> + transparent equal_to<void>
#include <cstdio>
#include <functional>
#include <string>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::equal_to<> >::value, "equal_to<> transparent");
  static_assert(!has_it<std::equal_to<int> >::value, "equal_to<int> not transparent");
  std::printf("i=%d %d\n", std::equal_to<int>()(3, 3), std::equal_to<int>()(3, 4));
  // heterogeneous comparisons (the point of the transparent specialization)
  std::printf("mix=%d %d\n", std::equal_to<>()(1, 1.0), std::equal_to<>()(1, 2));
  std::string s = "abc";
  std::printf("str=%d %d\n", std::equal_to<>()(s, "abc"), std::equal_to<>()(s, "abd"));
  constexpr bool c = std::equal_to<int>{}(2, 2);
  static_assert(c, "constexpr equal_to<int>");
  return 0;
}

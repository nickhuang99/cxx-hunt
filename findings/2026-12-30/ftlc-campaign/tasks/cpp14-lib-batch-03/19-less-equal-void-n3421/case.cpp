// N3421 std::less_equal (C++14): typed + transparent specialization
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::less_equal<> >::value, "less_equal<> transparent");
  static_assert(!has_it<std::less_equal<int> >::value, "less_equal<int> not transparent");
  std::printf("i=%d %d\n", std::less_equal<int>()(4, 4), std::less_equal<int>()(5, 4));
  std::printf("mix=%d %d\n", std::less_equal<>()(2, 2.5), std::less_equal<>()(2.5, 2));
  constexpr bool c = std::less_equal<int>{}(5, 5);
  static_assert(c, "constexpr less_equal<int>");
  return 0;
}

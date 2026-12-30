// N3421 std::modulus (C++14): typed modulus<int> + transparent modulus<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::modulus<> >::value, "modulus<> transparent");
  static_assert(!has_it<std::modulus<int> >::value, "modulus<int> not transparent");
  std::printf("i=%d neg=%d\n", std::modulus<int>()(9, 4), std::modulus<int>()(-9, 4));
  // mixed integral types via the transparent specialization
  std::printf("mix=%d long=%ld\n", std::modulus<>()(9, 4u), std::modulus<>()(9L, 4));
  constexpr int c = std::modulus<int>{}(17, 5);
  static_assert(c == 2, "constexpr modulus<int>");
  return 0;
}

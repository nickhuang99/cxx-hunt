// N3421 std::bit_or (C++14): typed bit_or<int> + transparent bit_or<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::bit_or<> >::value, "bit_or<> transparent");
  static_assert(!has_it<std::bit_or<int> >::value, "bit_or<int> not transparent");
  std::printf("i=%d\n", std::bit_or<int>()(0xF0, 0x0F));
  std::printf("mix=%d long=%ld\n", std::bit_or<>()(0xF0u, 0x0F), std::bit_or<>()(1L, 2));
  constexpr int c = std::bit_or<int>{}(8, 3);
  static_assert(c == 11, "constexpr bit_or<int>");
  return 0;
}

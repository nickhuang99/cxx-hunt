// N3421 std::bit_xor (C++14): typed bit_xor<int> + transparent bit_xor<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::bit_xor<> >::value, "bit_xor<> transparent");
  static_assert(!has_it<std::bit_xor<int> >::value, "bit_xor<int> not transparent");
  std::printf("i=%d\n", std::bit_xor<int>()(0xFF, 0x0F));
  std::printf("mix=%d long=%ld\n", std::bit_xor<>()(0xFFu, 0x0F), std::bit_xor<>()(5L, 3));
  constexpr int c = std::bit_xor<int>{}(12, 10);
  static_assert(c == 6, "constexpr bit_xor<int>");
  return 0;
}

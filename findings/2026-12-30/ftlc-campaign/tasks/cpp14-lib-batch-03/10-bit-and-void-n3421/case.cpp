// N3421 std::bit_and (C++14): typed bit_and<int> + transparent bit_and<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::bit_and<> >::value, "bit_and<> transparent");
  static_assert(!has_it<std::bit_and<int> >::value, "bit_and<int> not transparent");
  std::printf("i=%d\n", std::bit_and<int>()(0xF0, 0x3C));
  std::printf("mix=%d\n", std::bit_and<>()(0xF0u, 0x3C));
  std::printf("long=%ld\n", std::bit_and<>()(0xF0L, 0x3C));
  constexpr int c = std::bit_and<int>{}(12, 10);
  static_assert(c == 8, "constexpr bit_and<int>");
  return 0;
}

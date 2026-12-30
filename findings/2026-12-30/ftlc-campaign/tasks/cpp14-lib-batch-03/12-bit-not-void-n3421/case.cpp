// N3421 std::bit_not (C++14): typed bit_not<int> + transparent bit_not<void>:
// bit_not<> exists in C++14 (its typed counterpart is LWG 660).
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

int main() {
  static_assert(has_it<std::bit_not<> >::value, "bit_not<> transparent");
  static_assert(!has_it<std::bit_not<int> >::value, "bit_not<int> not transparent");
  std::printf("i=%d u=%u\n", std::bit_not<int>()(~0), std::bit_not<unsigned>()(0u));
  std::printf("v=%d\n", (int)std::bit_not<>()((unsigned char)0xF0));
  constexpr int c = std::bit_not<int>{}(~0);
  static_assert(c == 0, "constexpr bit_not<int>");
  return 0;
}

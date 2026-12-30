// N3421 / LWG 660 std::bit_not (C++14): ~x function object + transparent bit_not<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct Mask {
  unsigned v;
  unsigned operator~() const { return ~v & 0xFFu; }
};

int main() {
  static_assert(has_it<std::bit_not<> >::value, "bit_not<> transparent");
  static_assert(!has_it<std::bit_not<int> >::value, "typed not transparent");

  std::printf("i=%d u=%u\n", std::bit_not<int>()(0), std::bit_not<unsigned>()(0u));
  constexpr int c = std::bit_not<int>{}(~0);
  static_assert(c == 0, "constexpr bit_not<int>");
  std::printf("c=%d\n", c);
  // transparent: mixed/other type, deduced return type
  unsigned char uc = 0xF0;
  std::printf("uc=%d\n", (int)std::bit_not<>{}(uc));
  Mask m{0x0F};
  std::printf("m=%u\n", std::bit_not<>{}(m));
  return 0;
}

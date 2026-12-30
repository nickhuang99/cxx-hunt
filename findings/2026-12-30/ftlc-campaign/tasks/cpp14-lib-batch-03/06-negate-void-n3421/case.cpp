// N3421 std::negate (C++14): typed negate<int> + transparent negate<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct N { int v; };
N operator-(const N& a) { return N{-a.v}; }

int main() {
  static_assert(has_it<std::negate<> >::value, "negate<> transparent");
  static_assert(!has_it<std::negate<int> >::value, "negate<int> not transparent");
  std::printf("i=%d d=%.2f\n", std::negate<int>()(5), std::negate<>()(2.5));
  constexpr int c = std::negate<int>{}(-6);
  static_assert(c == 6, "constexpr negate<int>");
  std::printf("n=%d\n", std::negate<>{}(N{3}).v);
  return 0;
}

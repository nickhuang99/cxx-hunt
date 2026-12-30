// N3421 std::divides (C++14): typed divides<int> + transparent divides<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct D { int v; };
D operator/(const D& a, const D& b) { return D{a.v / b.v}; }

int main() {
  static_assert(has_it<std::divides<> >::value, "divides<> transparent");
  static_assert(!has_it<std::divides<int> >::value, "divides<int> not transparent");
  std::printf("i=%d d=%.2f\n", std::divides<int>()(9, 3), std::divides<>()(7, 2.0));
  constexpr int c = std::divides<int>{}(20, 4);
  static_assert(c == 5, "constexpr divides<int>");
  std::printf("s=%d\n", std::divides<>{}(D{12}, D{4}).v);
  return 0;
}

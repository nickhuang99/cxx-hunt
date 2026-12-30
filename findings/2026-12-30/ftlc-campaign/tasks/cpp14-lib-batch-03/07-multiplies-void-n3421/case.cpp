// N3421 std::multiplies (C++14): typed multiplies<int> + transparent multiplies<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct Mat { int v; };
Mat operator*(const Mat& a, const Mat& b) { return Mat{a.v * b.v}; }

int main() {
  static_assert(has_it<std::multiplies<> >::value, "multiplies<> transparent");
  static_assert(!has_it<std::multiplies<int> >::value, "multiplies<int> not transparent");
  std::printf("i=%d d=%.2f\n", std::multiplies<int>()(6, 7), std::multiplies<>()(2, 1.5));
  constexpr int c = std::multiplies<int>{}(3, 5);
  static_assert(c == 15, "constexpr multiplies<int>");
  std::printf("m=%d\n", std::multiplies<>{}(Mat{4}, Mat{5}).v);
  return 0;
}

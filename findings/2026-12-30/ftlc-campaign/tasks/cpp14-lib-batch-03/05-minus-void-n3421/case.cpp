// N3421 std::minus (C++14): typed minus<int> + transparent minus<void>
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct Vec { int x; };
Vec operator-(const Vec& a, const Vec& b) { return Vec{a.x - b.x}; }

int main() {
  static_assert(has_it<std::minus<> >::value, "minus<> transparent");
  static_assert(!has_it<std::minus<int> >::value, "minus<int> not transparent");
  std::printf("i=%d d=%.2f\n", std::minus<int>()(7, 3), std::minus<>()(5, 1.5));
  constexpr int c = std::minus<int>{}(9, 4);
  static_assert(c == 5, "constexpr minus<int>");
  std::printf("v=%d\n", std::minus<>{}(Vec{9}, Vec{4}).x);
  return 0;
}

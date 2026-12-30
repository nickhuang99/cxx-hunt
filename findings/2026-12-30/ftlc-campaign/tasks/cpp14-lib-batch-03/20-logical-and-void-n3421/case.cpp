// N3421 std::logical_and (C++14): typed + transparent specialization
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct B { int n; explicit operator bool() const { return n != 0; } };
int main() {
  static_assert(has_it<std::logical_and<> >::value, "logical_and<> transparent");
  static_assert(!has_it<std::logical_and<int> >::value, "logical_and<int> not transparent");
  std::printf("i=%d %d %d %d\n", std::logical_and<int>()(1, 1), std::logical_and<int>()(1, 0),
              std::logical_and<int>()(0, 1), std::logical_and<int>()(0, 0));
  std::printf("mix=%d %d\n", std::logical_and<>()(1, 2.5), std::logical_and<>()(0, 2.5));
  // short-circuit: second argument is not evaluated when the first is false
  int hits = 0;
  auto bump = [&hits]() -> bool { ++hits; return true; };
  bool r1 = std::logical_and<>{}(false, bump());
  bool r2 = std::logical_and<>{}(true, bump());
  std::printf("sc=%d %d hits=%d\n", (int)r1, (int)r2, hits);
  constexpr bool c = std::logical_and<int>{}(1, 1);
  static_assert(c, "constexpr logical_and<int>");
  return 0;
}

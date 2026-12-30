// N3421 std::plus (C++14): typed plus<int> + transparent plus<void> (deduced params/return)
#include <cstdio>
#include <functional>
#include <string>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct Meter { int v; };
Meter operator+(const Meter& a, const Meter& b) { return Meter{a.v + b.v}; }

int main() {
  static_assert(has_it<std::plus<> >::value, "plus<> transparent");
  static_assert(!has_it<std::plus<int> >::value, "plus<int> not transparent");

  std::printf("i=%d d=%.2f\n", std::plus<int>()(2, 3), std::plus<>()(1, 2.5));
  constexpr int ci = std::plus<int>{}(3, 4);
  static_assert(ci == 7, "constexpr plus<int>");
  // cppreference plus_void example: string + const char*
  std::string a = "Hello ";
  const char *b = "world";
  auto sp = std::plus<void>{};
  std::printf("s=%s\n", sp(a, b).c_str());
  // user type: deduced return
  std::printf("m=%d\n", std::plus<>{}(Meter{1}, Meter{2}).v);
  return 0;
}

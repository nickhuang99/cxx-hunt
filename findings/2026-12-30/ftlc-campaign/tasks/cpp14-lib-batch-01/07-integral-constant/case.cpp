// N3545 — Improved std::integral_constant (C++14): integral_constant gains operator()()
// (constexpr, noexcept) so it can serve as a compile-time function object.
#include <type_traits>
#include <cstdio>

using IC = std::integral_constant<int, 42>;
static_assert(IC::value == 42, "value");
static_assert(std::is_same<IC::value_type, int>::value, "value_type");
static_assert(std::is_same<IC::type, IC>::value, "type");
static_assert(IC()() == 42, "N3545: operator()() returns the wrapped value");
static_assert(IC{}() == 42, "call with no args");
static_assert(std::true_type{}() == true, "true_type callable");
static_assert(std::false_type{}() == false, "false_type callable");
static_assert(noexcept(IC{}()), "operator() is noexcept");
static_assert(int(IC{}) == 42, "conversion operator");
static_assert(IC{}.operator()() == 42, "explicit operator() call");

constexpr int fobj() {
  std::integral_constant<int, 7> c;
  return c() + int(c);
}
static_assert(fobj() == 14, "constexpr call + conversion");

// integral_constant<bool,true> as a nullary predicate function object
template <class Pred>
constexpr bool check() {
  return Pred{}();
}
static_assert(check<std::integral_constant<bool, true>>(), "predicate-style call");
static_assert(!check<std::integral_constant<bool, false>>(), "predicate-style call false");

// all the type traits derive from integral_constant -> a trait object is callable too
static_assert(std::is_integral<int>()(), "trait object callable (is_integral)");
static_assert(!std::is_integral<double>()(), "trait object callable false");

int main() {
  IC ic;
  int a = ic();
  int b = ic.operator()();
  std::printf("%d %d %d %d %d %d\n", a, b, int(ic), (int)std::true_type{}(), (int)std::is_integral<int>{}(),
              fobj());
  return 0;
}

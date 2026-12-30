// N3421 — Transparent operator function objects (C++14): std::less<> & friends are
// specializations of the void template with an `is_transparent` typedef and deduced
// parameter/return types, so they can be used with heterogeneous operand types (see N3657).
#include <functional>
#include <type_traits>
#include <cstdio>

template <class...>
struct voider { using type = void; };

template <class T, class = void>
struct has_is_transparent : std::false_type {};
template <class T>
struct has_is_transparent<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

struct P {
  int v;
};
bool operator<(const P& a, const P& b) { return a.v < b.v; }
bool operator>(const P& a, const P& b) { return a.v > b.v; }

int main() {
  std::less<> l;
  std::greater<> g;
  std::less_equal<> le;
  std::greater_equal<> ge;
  std::equal_to<> eq;
  std::not_equal_to<> ne;

  // is_transparent exists on every void specialization (unspecified type — only presence is required)
  static_assert(has_is_transparent<std::less<>>::value, "less<> is transparent");
  static_assert(has_is_transparent<std::greater<>>::value, "greater<> is transparent");
  static_assert(has_is_transparent<std::less_equal<>>::value, "less_equal<> is transparent");
  static_assert(has_is_transparent<std::greater_equal<>>::value, "greater_equal<> is transparent");
  static_assert(has_is_transparent<std::equal_to<>>::value, "equal_to<> is transparent");
  static_assert(has_is_transparent<std::not_equal_to<>>::value, "not_equal_to<> is transparent");
  static_assert(!has_is_transparent<std::less<int>>::value, "less<int> is NOT transparent");

  // deduced parameter types: mixed int/double and int/float comparisons
  bool r1 = l(1, 2.5);    // 1 < 2.5
  bool r2 = g(1, 2.5);    // 1 > 2.5
  bool r3 = le(1, 1.0);
  bool r4 = ge(2.5, 1);
  bool r5 = eq(1, 1.0f);
  bool r6 = ne(1, 2.5);

  // pointer comparison
  int arr[3] = {0, 1, 2};
  int* p1 = &arr[0];
  int* p2 = &arr[2];
  bool r7 = l(p1, p2);
  bool r8 = g(p2, p1);

  // user type with a homogeneous operator<
  P x{1}, y{2};
  bool r9 = l(x, y);
  bool r10 = g(y, x);

  // constexpr call (C++14: operator() of the void specializations is constexpr)
  constexpr bool cr = std::less<>{}(1, 2) && std::greater<>{}(2, 1);
  static_assert(cr, "constexpr less<>/greater<>");

  // std::less<> is a distinct type from std::less<int>:
  // the void specialization does NOT carry first_argument_type/second_argument_type
  static_assert(!std::is_same<std::less<>, std::less<int>>::value, "less<> != less<int>");
  static_assert(std::is_same<std::less<int>::first_argument_type, int>::value, "less<int> keeps arg types");

  std::printf("%d %d %d %d %d %d %d %d %d %d %d\n", r1, r2, r3, r4, r5, r6, r7, r8, r9, r10,
              (int)cr);
  return 0;
}

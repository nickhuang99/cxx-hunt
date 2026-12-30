// N4389 — std::bool_constant<B>; std::integral_constant<bool,B> alias, usable in partial specialization.
#include <cstdio>
#include <type_traits>
#include <utility>

struct A {};
struct B : A {};

template <class...> using void_t = void;

template <class T, class = void> struct is_lt : std::false_type {};
template <class T> struct is_lt<T, void_t<decltype(std::declval<T>() < std::declval<T>())>> : std::true_type {};

template <bool B> struct pick;
template <> struct pick<true> { static const char* f() { return "yes"; } };
template <> struct pick<false> { static const char* f() { return "no"; } };

int main() {
  // bool_constant is an alias for integral_constant<bool, B>
  static_assert(std::is_same<std::bool_constant<true>, std::integral_constant<bool, true>>::value, "");
  static_assert(std::is_same<std::bool_constant<false>, std::false_type>::value, "false_type alias");
  static_assert(std::is_same<std::bool_constant<true>, std::true_type>::value, "true_type alias");
  static_assert(std::bool_constant<(1 == 1)>::value, "constexpr context");
  static_assert(!std::bool_constant<false>::value, "");
  static_assert(noexcept(std::bool_constant<true>::value), "");
  static_assert(std::is_base_of<std::bool_constant<true>, std::true_type>::value, "");
  static_assert(std::is_convertible<std::bool_constant<true>, bool>::value, "operator value()");
  // usable as a condition source for partial specialization and conditional_t
  static_assert(std::is_same<std::conditional_t<std::bool_constant<true>::value, int, long>, int>::value, "");
  static_assert(std::is_same<std::conditional<std::bool_constant<true>::value, int, long>::type, int>::value, "");
  // A family of bool_constant-typed traits from the standard library are all "true_type-ish"
  static_assert(std::is_base_of<std::bool_constant<true>, std::is_copy_constructible<A>>::value, "");

  std::printf("bool_constant true=%d false=%d types=%d/%d/%d conv=%d traits=%d it=%d/%d pick=%s/%s\n",
              (int)std::bool_constant<true>::value, (int)std::bool_constant<false>::value,
              (int)std::is_same<std::bool_constant<true>, std::true_type>::value,
              (int)std::is_same<std::bool_constant<false>, std::false_type>::value,
              (int)std::is_base_of<std::integral_constant<bool, true>, std::bool_constant<true>>::value,
              (int)std::is_convertible<std::bool_constant<true>, bool>::value,
              (int)std::is_base_of<std::bool_constant<true>, std::is_copy_constructible<A>>::value,
              (int)is_lt<int>::value, (int)is_lt<A>::value,
              pick<std::bool_constant<true>::value>::f(), pick<std::bool_constant<false>::value>::f());
  return 0;
}

// cpp23-lib-batch-17 / declval — std::declval (utility/declval; C++14 [declval] return type decltype)
#include <utility>
#include <type_traits>
#include <cstdio>
struct NoDefault {
  NoDefault() = delete;
  int foo() const { return 7; }
};
struct Incomplete;
template <class T, class = void> struct has_foo : std::false_type {};
template <class T> struct has_foo<T, std::void_t<decltype(std::declval<T>().foo())>> : std::true_type {};
template <class T, class = void> struct can_add : std::false_type {};
template <class T> struct can_add<T, std::void_t<decltype(std::declval<T>() + std::declval<T>())>> : std::true_type {};
int main() {
  static_assert(std::is_same_v<decltype(std::declval<int>()), int&&>);
  static_assert(std::is_same_v<decltype(std::declval<int&>()), int&>);
  static_assert(std::is_same_v<decltype(std::declval<int&&>()), int&&>);
  static_assert(std::is_same_v<decltype(std::declval<const int&>()), const int&>);
  static_assert(std::is_same_v<decltype(std::declval<void>()), void>);
  // incomplete types and pointer/reference collapsing ([declval]: T&& collapses)
  static_assert(std::is_same_v<decltype(std::declval<Incomplete*>()), Incomplete*&&>);
  static_assert(std::is_same_v<decltype(std::declval<Incomplete&>()), Incomplete&>);
  static_assert(noexcept(std::declval<int>()));
  static_assert(std::is_same_v<decltype(std::declval<NoDefault>().foo()), int>);
  static_assert(has_foo<NoDefault>::value);
  static_assert(!has_foo<int>::value);
  static_assert(can_add<int>::value && !can_add<NoDefault>::value);
  int a = 1, b = 2;
  using R = decltype(std::declval<NoDefault>().foo());
  R n = a + b;
  std::printf("rref=%d lref=%d void=%d nodef=%d add=%d n=%d\n",
              (int)std::is_rvalue_reference_v<decltype(std::declval<int>())>,
              (int)std::is_lvalue_reference_v<decltype(std::declval<int&>())>,
              (int)std::is_void_v<decltype(std::declval<void>())>,
              (int)has_foo<NoDefault>::value, (int)can_add<int>::value, n);
}

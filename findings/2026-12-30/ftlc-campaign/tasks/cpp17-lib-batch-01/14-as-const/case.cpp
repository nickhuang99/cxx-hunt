// P0007R1 — std::as_const: const-qualify an lvalue without changing its category.
#include <cstdio>
#include <type_traits>
#include <utility>
#include <string>

int main() {
  int x = 5;
  const int cx = 6;
  // as_const result type
  static_assert(std::is_same<decltype(std::as_const(x)), const int&>::value, "as_const(int&) -> const int&");
  static_assert(std::is_same<decltype(std::as_const(cx)), const int&>::value, "idempotent on const");
  static_assert(std::is_same<decltype(std::as_const(std::declval<int&>())), const int&>::value, "");
  static_assert(!std::is_same<decltype(std::as_const(x)), const int>::value, "reference preserved");
  static_assert(noexcept(std::as_const(x)), "noexcept");

  // Const-ness actually blocks mutation and call-charge picking
  struct S { int f() { return 1; } int f() const { return 2; } };
  S s;
  static_assert(std::is_same<decltype(std::as_const(s)), const S&>::value, "");
  std::string str = "abc";
  std::printf("as_const=%d/%d/%d str=%s int=%d\n",
              s.f(), std::as_const(s).f(),
              (int)std::is_same<decltype(std::as_const(s)), const S&>::value,
              std::as_const(str).c_str(), std::as_const(x));

  // A typical use: passing a non-const lvalue to const-ref overload only
  // (compile-time checks; the const overload is chosen when wrapped)
  const int& ref = std::as_const(x);
  x = 10;
  std::printf("ref_sees=%d (as_const is a reference)\n", ref);
  return 0;
}

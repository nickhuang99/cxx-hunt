// Two distinct function templates f differ only in a C++20 parenthesized
// aggregate init S(1) vs S(2) inside a value-dependent template argument.
// Release clang drops the CXXParenListInitExpr when mangling, so both
// specialisations f<0> get the same mangled name, and so do their local
// classes L -> typeinfo objects collide.
#include <cstdio>
#include <typeinfo>
struct S { int a; };
template <int X> struct Arr {};
template <int N> auto f(Arr<N + S(1).a>) { struct L { int v = 10; }; return L{}; }
template <int N> auto f(Arr<N + S(2).a>) { struct L { int v = 20; }; return L{}; }
using A = decltype(f<0>(Arr<1>{}));
using B = decltype(f<0>(Arr<2>{}));
int main() {
  std::printf("A.v=%d B.v=%d\n", A{}.v, B{}.v);
  std::printf("same_type_info=%d\n", (int)(typeid(A) == typeid(B)));
  int handler = 0;
  try {
    throw A{};
  } catch (B &) {
    handler = 2;  // wrong handler: B is unrelated to A
  } catch (A &a) {
    handler = 1;
  }
  std::printf("handler=%d\n", handler);
  return 0;
}

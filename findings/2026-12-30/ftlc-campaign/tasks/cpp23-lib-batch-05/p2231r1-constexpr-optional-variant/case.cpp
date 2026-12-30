// P2231R1: constexpr for std::optional and std::variant
#include <optional>
#include <variant>
#include <cstdio>
constexpr int f(){
  std::optional<int> o;
  o.emplace(42);
  int a = *o;
  o.reset();
  o = 7;
  int b = o.value();
  std::variant<int, double> v;
  v.emplace<0>(3);
  int c = std::get<0>(v);
  v = 2.5;
  double d = std::get<1>(v);
  std::variant<int, double> w(1);
  v.swap(w);
  int e = std::get<0>(v);
  return a + b + c + e + (int)(d * 2.0);
}
static_assert(f() == 42 + 7 + 3 + 1 + 5);
int main(){ printf("f=%d\n", f()); }

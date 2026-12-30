// identifier with special meaning: module — still a valid identifier in C++20 outside module syntax
#include <cstdio>
struct S { int module; int operator+(const S& o) const { return module + o.module; } };
int module = 2;
template <class module> int twice(module v) { return v + v; }
int f(int module) { return module - 1; }
int main() {
  S a{10}, b{20};
  std::printf("%d %d %d %d\n", module, a + b, twice(5), f(30));
  return (module == 2 && a + b == 30 && twice(5) == 10 && f(30) == 29) ? 0 : 1;
}

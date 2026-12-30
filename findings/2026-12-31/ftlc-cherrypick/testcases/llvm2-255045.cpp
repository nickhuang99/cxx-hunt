#include <cstdio>

namespace N {
struct A {
  template<typename T>
  friend T f(A) { std::puts("N::f (hidden friend)"); return T{}; }
};
}

struct S {
  int f() const { return 0; }
  int g() const { return f<int>(N::A{}); }  // should be ill-formed
};

int main() { S{}.g(); }

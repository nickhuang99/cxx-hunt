// N2437 Explicit conversion operators — case.cpp (-std=c++11 -O0)
#include <cstdio>

struct Bool { bool v; operator bool() const { return v; } };
struct ExplicitBool { bool v; explicit operator bool() const { return v; } };
struct ExplicitInt { int v; explicit operator int() const { return v; } };

// explicit operator bool works in any contextual-bool context
template <class T> int cond(T& t) { return t ? 1 : 0; }

int main() {
  Bool b; b.v = true;
  ExplicitBool eb; eb.v = true;
  ExplicitBool eb_false; eb_false.v = false;
  ExplicitInt ei; ei.v = 42;

  if (eb) printf("if_eb=1\n"); else printf("if_eb=0\n");
  if (!eb_false) printf("if_eb_false=1\n");
  printf("bool_ctx=%d\n", eb ? 1 : 0);
  printf("cond=%d,%d\n", cond(b), cond(eb));
  printf("static_cast=%d\n", static_cast<int>(ei));
  int val = static_cast<int>(ei) + 1;
  printf("val=%d\n", val);
  printf("ternary=%d\n", eb ? 7 : 8);
  bool bb = static_cast<bool>(eb);
  printf("direct_bool=%d\n", (int)bb);
  return 0;
}

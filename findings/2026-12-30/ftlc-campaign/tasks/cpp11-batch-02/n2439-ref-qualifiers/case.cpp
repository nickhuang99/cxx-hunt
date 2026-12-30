// N2439 ref-qualifiers — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <utility>
#include <type_traits>

struct S {
  int v;
  static int calls_lvar, calls_rvar, calls_const_lvar;
  S(int x) : v(x) {}
  int value() & { ++calls_lvar; return v; }
  int value() && { ++calls_rvar; return v * 10; }
  int value() const & { ++calls_const_lvar; return v + 100; }
};
int S::calls_lvar = 0, S::calls_rvar = 0, S::calls_const_lvar = 0;

// the motivation: ref-qualified overload set makes move-from-temporary visible
struct T { int bits; T(int b) : bits(b) {} int bits_of() const & { return bits; } int bits_of() && { return -bits; } };

struct NoMove { int x; NoMove(int v) : x(v) {} NoMove(const NoMove&) = delete; };

int main() {
  S l(3);
  const S cl(4);
  printf("l&=%d r&=%d cl&=%d\n", l.value(), S(5).value(), cl.value());
  printf("counts=%d,%d,%d\n", S::calls_lvar, S::calls_rvar, S::calls_const_lvar);
  std::move(l).value();
  printf("after_move_l=%d r=%d\n", S::calls_lvar, S::calls_rvar);
  printf("T=%d,%d\n", T(7).bits_of(), (T(7)).bits_of());
  printf("member_lvalue=%d\n", l.v);
  // std::move on object then access (fine, still same object after value() calls)
  return 0;
}

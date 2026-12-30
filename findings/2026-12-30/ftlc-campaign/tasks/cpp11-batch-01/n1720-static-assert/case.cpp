// N1720: static_assert (C++11)
// Why: compile-time assertions without run-time cost, usable at namespace, class
// and template scope; [dcl.dcl] static_assert-declaration; cppreference language/static_assert
#include <cstdio>
template<int N> struct Fact { static_assert(N >= 0, "N must be non-negative"); enum { v = N * Fact<N-1>::v }; };
template<> struct Fact<0> { enum { v = 1 }; };
static_assert(sizeof(long) == 8, "LP64");
struct S { char c; int i; static_assert(sizeof(int) == 4, "int width"); };
static_assert(Fact<5>::v == 120, "factorial computed at compile time");
int main(){
  static_assert(1 + 1 == 2, "const expr");
  std::printf("fact5=%d sizeofS=%zu\n", (int)Fact<5>::v, sizeof(S));
  return 0;
}

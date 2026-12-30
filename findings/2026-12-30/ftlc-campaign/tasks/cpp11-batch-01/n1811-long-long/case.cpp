// N1811: long long (C++11)
// Why: C++98 only said a conforming implementation may support a 64-bit integral
// type named `long long` as an extension; C++11 [lex.type] makes `long long` and
// `unsigned long long` standard integer types with at least 64 value bits.
#include <climits>
#include <cstdio>
static_assert(sizeof(long long) >= 8, "LL width");
int main(){
  long long a = 9000000000000000000LL;
  unsigned long long b = 18446744073709551615ULL;
  long long c = -a;
  std::printf("%lld %llu %lld %d\n", a, b, c, LLONG_MAX == 9223372036854775807LL);
  // Literal type inference + arithmetic
  unsigned long long x = 1ULL << 63;
  std::printf("%llu\n", x);
  return 0;
}

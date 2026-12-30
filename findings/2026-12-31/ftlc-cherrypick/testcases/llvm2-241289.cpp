// C23 6.7.3.3p16: "Conversion to the enumerated type has the same semantics as
// conversion to the underlying type."  The underlying type here is bool, so
// 2.5 -> enum B is a conversion to bool (6.3.1.2): any nonzero value -> true.
// (6.3.1.4p1 excludes bool, so there is no out-of-range UB.)
// Correct output: 1
int printf(const char *, ...);
enum B : bool { F, T };
volatile double d = 2.5;
int main(void) {
  enum B b = d;
  printf("%d\n", b);
  return 0;
}

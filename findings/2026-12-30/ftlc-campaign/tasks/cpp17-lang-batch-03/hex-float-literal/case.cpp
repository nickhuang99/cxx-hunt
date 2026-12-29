// P0245R1 Hexadecimal floating-point literals (FTM) — C++17
// Reference: cppreference language/floating_literal.html; ISO N4659 [lex.fcon]
// Why: exact binary IEEE-754 literals without decimal round-trip (glibc's strtod already had them in C99).
#include <iostream>

int main() {
  double a = 0x1p3;        // 8
  double b = 0x1.8p1;      // 3
  double c = 0x.8p1;       // 1
  double d = 0X1P-2;       // 0.25
  float e = 0x1.8p2f;      // 6
  long double f = 0x1p4L;  // 16
  // NOTE: ftlc 0.5.5 accepts 0x1.8 (no exponent), 0x1p, 0x.p0 which gcc/clang reject as ill-formed
  //       (see verdict.md / issue-draft.md). This case stays strictly conforming so the 3-way matrix compares the supported feature.
  int ok = (a == 8.0 && b == 3.0 && c == 1.0 && d == 0.25 && e == 6.0f && f == 16.0L) ? 1 : 0;
  std::cout << static_cast<int>(a) << ' ' << static_cast<int>(b) << ' '
            << static_cast<int>(c) << ' ' << static_cast<int>(d * 4) << ' '
            << static_cast<int>(e) << ' ' << static_cast<int>(f) << ' ' << ok << '\n';
  return ok ? 0 : 1;
}

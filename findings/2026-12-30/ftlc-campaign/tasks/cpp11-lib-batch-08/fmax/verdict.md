# fmax — fmax/fmaxf/fmaxl

- page: numeric/math/fmax; paper: C++11 [c.math]
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=450a9cf22b3a | clang 23.1.7 cc=0 run=0 md5=450a9cf22b3a | ftlc 0.5.5 cc=0 run=0 md5=1a061b31e91a
- run_same=false
- verdict: **DIFF**
- note: DIFF: fmax(+0,-0) ftlc returns -0 (sign=1) gcc=clang return +0; fmax(-0,+0) ftlc +0, gcc/clang -0 — ftlc returns its FIRST argument on equal values (template impl `a > b || b != b ? a : b`; cmath.hpp:116-118 (template fmax; long double overload line 141)). cppreference: sign-of-zero behaviour is implementation-defined ('not required to be sensitive to the sign of zero') -> NOT a bug, recorded as documented divergence; dedup 0 hits

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.

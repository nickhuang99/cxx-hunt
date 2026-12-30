# fmin — fmin/fminf/fminl

- page: numeric/math/fmin; paper: C++11 [c.math]
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=9cf99e2a1787 | clang 23.1.7 cc=0 run=0 md5=9cf99e2a1787 | ftlc 0.5.5 cc=0 run=0 md5=58e7eca6594f
- run_same=false
- verdict: **DIFF**
- note: DIFF: fmin(+0,-0) ftlc returns -0 vs gcc=clang +0 (mirror of fmax; ftlc template returns first arg on equal; cmath.hpp:111-113). cppreference: sign-of-zero implementation-defined -> documented divergence, not a bug; dedup 0 hits

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.

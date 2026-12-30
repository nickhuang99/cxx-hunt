# issue-draft — fmin(+0.0, -0.0) returns the FIRST argument in ftlc (sign-of-zero divergence)

- Version: ftlc 0.5.5 (HEAD 04df8fc49ed8)
- Repro: repro_min.cpp (sign bit of `fmin(+0.0,-0.0)` and `fmin(-0.0,+0.0)`)
- Measured (x86-64, -std=c++11 -O0):
  - gcc 16.2.0 = clang 23.1.7: fmin(+0,-0)=+0, fmin(-0,+0)=-0
  - ftlc 0.5.5: fmin(+0,-0)=-0, fmin(-0,+0)=+0 — the FIRST argument when the two compare equal.
- Cause: ftlc `template<class A,class B> __ftl_fp2_t<A,B> fmin(A,B)` in src/rt/prelude/cmath.hpp:111-113 (`a < b || b != b ? a : b`); same for `fmax` at :116-118.
- Standard: [c.math] fmin/fmax defer to IEC 60559 / C11 F.10.9.2 — when one argument is +0 and the other -0 the sign of the result is implementation-defined; cppreference numeric/math/fmin (Notes): "This function is not required to be sensitive to the sign of zero".
- Assessment: NOT a conformance bug (permitted by the standard); a behavioural divergence visible only via signbit. For HP's judgement (likely WONTFIX / add a differences.md line). GitHub dedup: 0 hits.

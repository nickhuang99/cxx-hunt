# issue-draft — fmax(+0.0, -0.0) returns the FIRST argument in ftlc (sign-of-zero divergence)

- Version: ftlc 0.5.5 (HEAD 04df8fc49ed8)
- Repro: repro_min.cpp (`fmax(+0.0,-0.0)` sign bit; also `fmin`)
- Measured (x86-64, -std=c++11 -O0):
  - gcc 16.2.0 = clang 23.1.7: fmax(+0,-0)=+0, fmax(-0,+0)=-0; fmin(+0,-0)=+0, fmin(-0,+0)=-0 (mirror of IEEE 754-2008 maxNum/minNum: the "other" ordering)
  - ftlc 0.5.5: fmax(+0,-0)=-0, fmax(-0,+0)=+0; fmin(+0,-0)=-0, fmin(-0,+0)=+0 — always the FIRST argument when the two compare equal.
- Cause: ftlc template `template<class A,class B> __ftl_fp2_t<A,B> fmax(A,B)` in src/rt/prelude/cmath.hpp:116-118 (`a > b || b != b ? a : b`); the float overload at :115 calls fmaxf/fmax.
- Standard: [c.math] fmax/fmin defer to IEC 60559 / C11 F.10.9.2, which says the sign of zero result is implementation-defined when one arg is +0 and the other -0; cppreference (numeric/math/fmax, Notes) explicitly: "This function is not required to be sensitive to the sign of zero".
- Assessment: NOT a conformance bug (permitted by the standard); a behavioural divergence only visible via signbit. Report for HP's judgement, likely WONTFIX / document in differences.md. GitHub dedup: 0 hits.

# issue-draft (HP review before filing) — math_errhandling advertises MATH_ERREXCEPT only; errno not set for log/exp/pow

- Version: ftlc 0.5.5, source HEAD 04df8fc49ed8; host uname: Linux nick-HP x86_64
- Compile/run: `FTLC_NOCACHE=1 ftlc -std=c++11 -O0 repro_min.cpp -o out` (also -O0 gcc 16.2.0 / clang 23.1.7)
- Measured:
  - gcc 16.2.0 = clang 23.1.7: `math_errhandling=3` (MATH_ERRNO|MATH_ERREXCEPT); `log(-1)` sets errno=EDOM, `exp(1000)` and `log10(0)` set errno=ERANGE.
  - ftlc 0.5.5: `math_errhandling=2` (MATH_ERREXCEPT only); `FE_INVALID`/`FE_DIVBYZERO` are raised (correct), but errno stays 0 for `std::log(-1)`, `std::exp(1000)`, `std::pow(-1,0.5)`; `std::log10(0)` DOES set errno=ERANGE.
- Standard: [c.math] / C11 7.12.1: if MATH_ERRNO is set, functions set errno on domain/range errors; if MATH_ERREXCEPT is set, they raise a floating-point exception; the value of math_errhandling must be consistent with the functions' behaviour.
- ftlc's own docs/differences.md:57: "Math functions report errors through the floating-point flags. A few also set errno: sin, cos, tan, sincos, sinh, cosh, acosh, atanh, log10, erfc, tgamma, lgamma ...".
- Assessment: this is the documented ftlc design (flags, not errno), so it may be WONTFIX by design. The only inconsistency worth reporting is that `math_errhandling` does not reflect it in the `pow/log/exp` vs `log10` split — reporting is left to HP. 0 prior hits on GitHub.

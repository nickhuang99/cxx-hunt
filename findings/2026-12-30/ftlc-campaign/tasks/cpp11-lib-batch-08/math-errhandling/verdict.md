# math-errhandling — math_errhandling/MATH_ERRNO/MATH_ERREXCEPT

- page: numeric/math/math_errhandling; paper: C++11 math_error handling macros
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=9427d8cfc0d1 | clang 23.1.7 cc=0 run=0 md5=9427d8cfc0d1 | ftlc 0.5.5 cc=0 run=0 md5=c801f9a93dcb
- run_same=false
- verdict: **DIFF**
- note: DIFF: ftlc math_errhandling=2 (MATH_ERREXCEPT only) vs gcc=clang 3; ftlc sets FE_* correctly but errno stays 0 for log/exp/pow (documented limitation docs/differences.md:57 'A few also set errno: ... log10 ...'; std::log/log10(0) differs: log(0) errno not set, log10(0) errno IS set). NEW, dedup 0 hits -> issue-draft.md

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.

# 08-p2963r3-fold-expanded-constraints — 支持 (ftlc=clang 未实现 P2963R3 排序；但 ftlc 与 gcc 一致不接受该重载)

**Feature**: Ordering of constraints involving fold expressions — P2963R3 — ISO C++26 [temp.constr.fold]
**Why introduced**: constraints of the form `(A<T> && ...)` were folded atoms that never subsume `(C<T> && ...)` where `C = A && B`; C++26 normalizes fold-expanded constraints so `(C<T> && ...)` is more constrained than `(A<T> && ...)`.
**Local sources**: cppreference `language/constraints.html` ("Fold expanded constraints" section + example g() #1/#2), ISO draft `temp.constr.constr.html` §13.5.2.5.
**FTM**: no `__cpp` macro for P2963R3; `__cpp_fold_expressions` 201603L all three.

## 穿透性用例 (case.cpp + neg + probe)
- `probe_gcc.cpp` = the cppreference example: two overloads `requires (A<T> && ...)` vs `requires (C<T> && ...)` (C = A && B), call `g(1)`.
- `case.cpp`: same two overloads, `g(1, 2)` (prints which overload was selected if the feature works) + `neg_fold_nonpack.cpp` (`(true && ...)` — not a pack → ill-formed everywhere).

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp (`g(1,2)`) | **1** | **1** | **1** | all reject: gcc/ftlc `call of overloaded 'g' is ambiguous`, clang `no matching function` (clang rejected for const& binding? probe shows the real order, see below) |
| probe_gcc.cpp (`g(1)`) | **1** | **0** | **1** | gcc `call of overloaded 'g(int)' is ambiguous` (gcc 16.2.0 does NOT implement P2963R3 yet); clang 23.1.7 compiles runs rc=2 (selects #2 C<T> && ... — feature implemented); ftlc cc=1 `call to 'g' is ambiguous` (same as gcc) |
| neg_fold_nonpack.cpp | 1 | 1 | 1 | all reject |

Measured: cppreference `compiler_support/26.html` lists P2963R3 **GCC = blank (unimplemented), Clang 19**. ftlc 0.5.5 behaves like gcc (no ordering) not like clang → ftlc does NOT implement P2963R3 either; the verdict 四态: the positive probe does not compile on ftlc but **neither does on gcc** (gcc=ftlc), so this is not a gcc=clang DIFF. `case.cpp` (g(1,2)) is ambiguous on all 3.
**Verdict: 拒绝 / 未实现 (ftlc= gcc)** — feature not implemented in gcc 16.2.0 nor ftlc 0.5.5 (only clang 23.1.7 implements); no DIFF against ftlc (gcc==ftlc). Not a bug report.

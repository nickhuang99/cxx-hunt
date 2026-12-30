# 12-p3068r6-constexpr-exceptions — 支持 (runtime try/catch in constexpr) ; edge = clang/gcc 差异非 ftlc DIFF

**Feature**: constexpr exceptions — P3068R6 — ISO C++26 [expr.const] / [dcl.constexpr]
**Why introduced**: `try`/`catch` and `throw` inside a constexpr function become well-formed in C++26 as long as any exception is caught and not propagated out of the constant evaluation (`[expr.const]` 2.24 permits construction of an exception object when it is caught within E...); previously a try block/throw in a constant expression was ill-formed (cppreference: "throwing exceptions that are uncaught (since C++26) ... is disallowed").
**Local sources**: cppreference `language/constexpr.html` ("Even though try blocks and inline assembly are allowed in constexpr functions, throwing exceptions that are uncaught (since C++26) ... is still disallowed in a constant expression"), ISO draft `expr.const.html` (2.24).
**FTM**: `__cpp_constexpr_exceptions` — gcc 202411L; clang 23.1.7 MISSING; ftlc MISSING (known #701 class).

## 穿透性用例 (case.cpp + edge + neg + probe)
- `constexpr int f(int x){ try { if (x) throw x; } catch (int e) { return e + 1; } return 0; }` at runtime.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp (runtime) | 0 | 0 | 0 | same out `6 0`, md5 `384dff9e3897956a54ad023334f43d37` |
| edge_constexpr_var.cpp (`constexpr int v = f(5);`) | **0** | **1** | **1** | gcc accepts (runs `6`); clang rejects; **ftlc rejects** (same as clang) → gcc≠clang, NOT a ftlc DIFF |
| probe_no_throw_path.cpp (`constexpr int f(int x){ if (x) throw x; return 1; } static_assert(f(0)==1);`) | 0 | 0 | 0 | all accept |
| neg_uncaught.cpp (`constexpr int g(){ throw 1; }`) | 0 | 0 | 0 | compiled (never called in constant eval) — all 3 agree |

## analysis
- ftlc and clang 23.1.7 both REFUSE constant-evaluating a caught throw (`constexpr variable 'v' must be initialized by a constant expression`); gcc 16.2.0 ACCEPTS (prints `6`). gcc != clang ⇒ **not a ftlc DIFF** (two compilers disagree, ftlc sides with clang).
- The runtime path (try/throw/catch compile fine, output `6 0`) agrees on all three. Probe `k12` (`constexpr int f(int x){try{if(x) throw x; ...} catch(int e){return e+1;} return 0;} static_assert(f(0)==0);` non-throwing path) — all 3 agree cc=0 run 6.
- FTM `__cpp_constexpr_exceptions`: gcc 202411L only; ftlc/clang missing (#701 class, not re-reported).
**Verdict: 支持** for the runtime form (three-way identical); the constant-evaluated caught-throw is a gcc-vs-clang(clang==ftlc) discrepancy — documented as note, not a DIFF.

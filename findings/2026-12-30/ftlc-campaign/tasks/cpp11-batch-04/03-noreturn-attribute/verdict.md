# 03-noreturn-attribute — 支持

**Feature**: Attributes, [[noreturn]] (FTM)* — N2761 (attributes syntax), [[noreturn]] — ISO C++11 [dcl.attr.noreturn]
**Why introduced**: standard attribute syntax `[[...]]` and the `noreturn` attribute telling the compiler that a function does not return, enabling dead-code elimination and suppressing missing-return diagnostics.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/noreturn.html`, `.../en/cpp/language/attributes.html`. FTM: `__cpp_attributes=200809L` on all three.

## 穿透性用例
- `case.cpp`: `[[noreturn]] void die(int)` with printf + exit; `[[noreturn]] void die2();` declared then defined without repeating the attribute; `[[noreturn]]` on a struct member function `R::fail()`; branch calling a noreturn function before `return x*2` (no missing-return warning/error); a call after which subsequent code is unreachable; exit code from the noreturn callee propagates (run rc=1 all three).
- `edge_on_variable.cpp`: `[[noreturn]] int g = 1;` — gcc accepts (warning only, cc=0), clang rejects (`error: 'noreturn' attribute only applies to functions`, cc=1), ftlc cc=0. gcc≠clang ⇒ **not DIFF** (recorded as a boundary note: ftlc agrees with gcc here).
- `edge_noreturn_returns.cpp`: `[[noreturn]] int bad() { return 1; }` — all three **accept** (cc=0; returning from a noreturn function is UB, not a required diagnostic: [dcl.attr.noreturn]/2 is "should" wording / UB); runtime outcomes differ (gcc 132 SIGILL, clang 139 SIGSEGV, ftlc 1) — undefined behaviour, not a verdict input.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/1 | 0/1 | 0/1 | true, md5 `33240af6df932a7492f0e319fc9e53e0` |
| edge_on_variable.cpp | 0/1 | 1/NA | 0/1 | gcc=ftlc accept, clang reject — not DIFF |
| edge_noreturn_returns.cpp | 0/132 | 0/139 | 0/1 | all accept; UB run |

Stdout (all three, case.cpp): `classify 10 / tail / die 1` (joined by ~), run rc=1.

**Verdict: 支持** — the positive penetrating case (declaration, definition, member, unreachable-after-call) agrees on compile and run across the three; the attribute-on-variable boundary is gcc=ftlc vs clang so it is not a DIFF.

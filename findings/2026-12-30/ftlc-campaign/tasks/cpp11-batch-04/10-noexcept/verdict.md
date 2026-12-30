# 10-noexcept — 支持

**Feature**: noexcept — N3050 — ISO C++11 [except.spec], [except.unexpected]
**Why introduced**: a compile-time-queryable, non-throwing exception specification (`noexcept` / `noexcept(expr)`) replacing dynamic exception specifications; enables `std::vector` to relocate elements by move when the move ctor is `noexcept` and calls `std::terminate` on a violated noexcept spec.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/noexcept_spec.html`, `.../en/cpp/language/noexcept.html`. FTM: `__cpp_noexcept_function_type=201510L` (C++17 macro) on ftlc only — no C++11 FTM for noexcept; recorded as observation.

## 穿透性用例
- `case.cpp`: `noexcept` function, `noexcept(false)`, `noexcept` operator on calls (`noexcept(good())=1`, `noexcept(maybe())=0`, `noexcept(throws())=0`, `noexcept(throwing_fn())=0`, `noexcept(1+1)=1`, `noexcept(good)=1`); `std::is_nothrow_move_constructible<Quiet>` true / `<Throwing>` false / `is_nothrow_default_constructible<Quiet>` false because its default ctor is user-provided? (prints 1 1 0); `std::vector` growth uses move on `Quiet` (prints `quietmove` twice) and move on `Throwing` (prints `throwmove` twice); function pointer `void (*fp)() noexcept = good; fp();`; `try { throws(); } catch(int)` → `caught 1`.
- `edge_terminate.cpp`: `void bad() noexcept { throw 1; }` called → all three compile and **terminate via SIGABRT** (rc=134), i.e. `std::terminate` on a noexcept violation; no stdout, `same_out=true` (empty md5 `d41d8cd9...`).

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `9bd492c00a649a5d9796e881570240fe` |
| edge_terminate.cpp | 0/134 | 0/134 | 0/134 | true (empty stdout), `std::terminate` SIGABRT all three |

Stdout (all three, case.cpp, ~-joined): `noex 1 0 0 0 1 1~ft 1 1 0~quietmove~quietmove~throwmove~throwmove~caught 1`.

Probe note (not a DIFF): in C++11 the noexcept spec is not part of the function type for conversion — `void (*p)() noexcept = g;` from a potentially-throwing `g` is accepted by gcc (cc=0) while clang and ftlc both reject (`target exception specification is not superset of source` / `invalid conversion ... to 'void (*)() noexcept'`); gcc≠clang so not a DIFF, and C++17 changed the rule (P0012R1) so this probe is outside the C++11 mandate.

**Verdict: 支持** — noexcept spec/operator, nothrow traits, vector relocation, function-pointer noexcept and noexcept violation (std::terminate) agree byte-for-byte.

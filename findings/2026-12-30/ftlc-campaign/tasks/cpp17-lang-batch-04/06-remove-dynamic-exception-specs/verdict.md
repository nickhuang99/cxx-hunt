# 06-remove-dynamic-exception-specs — DIFF

**Feature**: Removing dynamic exception specifications — P0003R5 — ISO C++17 [except.spec]
**Why introduced**: `throw(T)` dynamic exception specifications were a runtime cost and deprecated in C++11; C++17 removes them entirely; `noexcept`/`noexcept(expr)`/`throw()` (deprecated, == noexcept(true)) remain.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/except_spec.html` ("Dynamic exception specification (until C++17)" / "(deprecated in C++11) (removed in C++17)"; `throw(type-id-list)`); `noexcept_spec.html`. FTM `__cpp_noexcept_function_type=201510L` (all 3).

## Positive (what remains in C++17)
`case.cpp`: `noexcept` is part of the function type (`static_assert` void() vs void() noexcept), noexcept→plain function-pointer conversion, `noexcept(expr)` computed from a trait, conditional noexcept, catch/throw. `edge_throw_empty.cpp`: `void f() throw();` (valid, deprecated in C++17; equivalent to noexcept(true)).
- case.cpp: all 3 cc=0 run=0, md5 `8110f864e9a61bef69103de6090e7b03` — `takes_plain / takes_noexcept / noexcept 0 1 1 / types 0 1 / caught 42`
- edge_throw_empty.cpp: all 3 cc=0 run=0, md5 `06e59e045b22a19d50cd80146afaa060` — `throw() ok`

## Negative — DIFF (removed `throw(T)` still accepted)
`neg_dynamic_spec.cpp` / `min_dynamic_spec.cpp`:
```cpp
void f() throw(int);
int main() { return 0; }
```
| compiler | cc | first diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `error: ISO C++17 does not allow dynamic exception specifications` |
| clang 23.1.7 | 1 | `error: ISO C++17 does not allow dynamic exception specifications [-Wdynamic-exception-spec]` |
| ftlc 0.5.5 | **0** | (no diagnostic; binary runs rc=0) |

Also probed: a definition `void f() throw(int) {}` is likewise accepted by ftlc. Under `-std=c++11` and `-std=c++14` gcc only warns (deprecated), so the removal is C++17-specific; ftlc accepts in c++11/14/17/20/23 and never reports `__cplusplus` other than 202302L.

**Verdict: DIFF** — the surviving noexcept/throw() semantics match; the removed dynamic exception specification is still accepted → candidate bug, see `issue-draft.md`.

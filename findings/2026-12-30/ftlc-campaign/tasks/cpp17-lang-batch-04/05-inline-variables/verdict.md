# 05-inline-variables — DIFF

**Feature**: Inline variables (FTM)* — P0386R2 — ISO C++17 [dcl.inline]
**Why introduced**: header-only code can define one shared object (`inline int x = ...;` / `inline static int n;` / `constexpr static int K;`) without an out-of-line definition or an ODR multiple-definition error.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/inline.html` ("Inline variables" section; "The inline specifier cannot be used with a function or variable (since C++17) declaration at block scope"); `[dcl.inline]/2`. FTM `__cpp_inline_variables=201606L` (all 3).

## Positive (case.cpp + tu2.cpp, two TUs)
`inline int shared_counter = 0;` in header.h included by both TUs, `struct S { inline static int n = 42; static constexpr int K = 7; }`, address identity across TUs (`&shared_counter == tu2_counter_ref()`, `&S::n == tu2_s_n_ref()`), an ordinary single-TU `int g_plain` for contrast.
- gcc cc=0 run=0 | clang cc=0 run=0 | ftlc cc=0 run=0 — SAME OUT md5 `21f0a571aaf5f0561fac71554e92476a`
- stdout: `tu_shared 1 1 52 / tu_plain 142 / S_n 44 1 1 / K 11`

## Negative — DIFF (block-scope inline variable)
`neg_inline_block_scope.cpp`:
```cpp
int main() { inline int bad = 0; return bad; }
```
| compiler | cc | first diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `error: 'inline' specifier invalid for variable 'bad' declared at block scope` |
| clang 23.1.7 | 1 | `error: inline declaration of 'bad' not allowed in block scope` |
| ftlc 0.5.5 | **0** | (no diagnostic; binary runs rc=0) |

Minimal reproducer: `min_block_inline.cpp` (same 1-line body). ftlc accepts with and without `-Wall`.
Rule: C++17 [dcl.inline]/2 "The inline specifier shall not be applied to a block-scope variable"; cppreference inline.html line 219.

**Verdict: DIFF** — positive inline-variable semantics correct; ill-formed block-scope inline accepted → candidate bug, see `issue-draft.md`.

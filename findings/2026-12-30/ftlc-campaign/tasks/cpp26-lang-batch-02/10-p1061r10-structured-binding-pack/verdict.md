# 10-p1061r10-structured-binding-pack — 支持 (positive) + DIFF (non-template pack accepted)

**Feature**: Structured bindings can introduce a pack — P1061R10 — ISO C++26 [dcl.struct.bind]
**Why introduced**: `auto [a, ...rest] = t;` / `auto [...xs] = t;` — decomposing a tuple-like or aggregate into a fixed prefix + a structured-binding pack; the identifier with `...` must declare a templated entity; # of non-pack names ≤ S; pack size = S - N + 1 (can be zero).
**Local sources**: cppreference `language/structured_binding.html` ("A structured binding pack", the C++26 note + `now_i_know_my` example); ISO draft `dcl.struct.bind.html` §1/3.
**FTM**: `__cpp_structured_bindings` — gcc/clang 202411L, ftlc 201606L (known #701).

## 穿透性用例 (case.cpp + neg ×2)
- `auto [a, ...rest] = C{1,2,3}` (aggregate), `auto [a, ...rest, z] = C{1,2,3}` (prefix + suffix), `auto [...ps] = std::tuple{1,2,3,4}` (all-pack) inside templates; plus tuple.
- Output: `3 5 4 6` (f(C)=a+sizeof...=1+2=3; h(C)=a+z+1=5; cnt=4; tuple 5+1=6) all three same md5 `88ab69d1a06965199dbed9a42c19bb95` → **支持** positive.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out md5 `88ab69d1a06965199dbed9a42c19bb95` |
| neg_too_few.cpp (2 fixed names + pack into 1-element aggregate) | 1 | 1 | 1 | all reject (too many names) |
| neg_non_template.cpp (non-template `auto [a, ...rest] = s;` in main) | 1 | 1 | **0** | gcc: `structured binding ... pack declaration outside of template`; clang: `pack declaration outside of template`; **ftlc cc=0**, runs rc=3 → DIFF |

## DIFF (ill-formed accepted by ftlc)
`neg_non_template.cpp`:
```cpp
struct S { int a, b, c; };
int main() { S s{1,2,3}; auto [a, ...rest] = s; return a + (int)sizeof...(rest); }
```
- gcc 16.2.0 cc=1 (`structured binding pack declaration outside of template`), clang 23.1.7 cc=1 (`pack declaration outside of template`), ftlc 0.5.5 cc=0 (runs rc=3: a=1, sizeof...(rest)=2 — the pack is correctly 2 but the "must declare a templated entity" rule is not enforced).
- cppreference `language/structured_binding.html`: "The identifier must declare a templated entity. (since C++26)"; ISO [dcl.struct.bind]/1 "An sb-identifier that contains an ellipsis introduces a structured binding pack ([temp.variadic])".
- dedup: `dedup-search.txt` ("structured binding pack" total=3 — #327 closed/unrelated (P1061 not supported, old), #359/#399 unrelated; "structured binding constexpr" total=1 #399 unrelated).
**Verdict: 支持** for the positive; **DIFF** on the non-template pack (ill-formed accepted by ftlc) → `issue-draft.md`.

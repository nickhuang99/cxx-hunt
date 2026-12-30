# 16-p0846r0-adl-function-templates-not-visible — 支持

**Feature**: ADL and function templates that are not visible — P0846R0 — ISO C++20 [basic.lookup.argdep]
**Why introduced**: pre-C++20 ADL failed when the found entity was a function template and the name was not visible in an ordinary lookup at the point of use (e.g. a template-id `f<1>(t)`); P0846R0 makes ADL find the function template in the associated namespace.
**Local sources**: /mnt/sda3/diabloforum/cxx-2026-12-02/basic.lookup.argdep.html ([basic.lookup.argdep] — associated namespaces; "ADL from the instantiation context")

## 穿透性用例 (case.cpp)
- namespace N { template<int X> int f(S); } and a template<class T> helper calling `f<1>(t)` with a name not declared at the call site — resolved by ADL; plus a visible-template control g(s)

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `5930f6b47cee0e32ad5b1a384c9618fe` |

Stdout (all three identical): `f=11\ng=4\n`

Negative: neg_no_template_visible.cpp: calling an undeclared non-template function f(s) where ADL finds nothing → rejected by all three (1/1/1).

FTM: (no FTM macro for P0846R0)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 5930f6b47cee0e32ad5b1a384c9618fe); negative cases rejected by all three.
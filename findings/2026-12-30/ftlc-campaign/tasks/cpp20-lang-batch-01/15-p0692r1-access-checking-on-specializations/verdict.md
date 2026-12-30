# 15-p0692r1-access-checking-on-specializations — 支持

**Feature**: Access checking on specializations — P0692R1 — ISO C++20 [class.access.spec]
**Why introduced**: access of an explicit specialization's members is checked in the context of the specialization declaration, not the primary template; a specialization may declare its own access that differs from the primary.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html (P0692R1 row); ISO [class.access.spec]; cppreference language/access.html

## 穿透性用例 (case.cpp)
- template<class T> class A with a private default ctor + public make(); explicit specialization template<> class A<B> with a public ctor and its own member v — A<B> b; is well-formed; A<int>::make() still uses the primary

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `244d8b6dc695989609e9efa06f32db14` |

Stdout (all three identical): `b=42\na=5\n`

FTM: (no FTM macro for P0692R1)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 244d8b6dc695989609e9efa06f32db14).
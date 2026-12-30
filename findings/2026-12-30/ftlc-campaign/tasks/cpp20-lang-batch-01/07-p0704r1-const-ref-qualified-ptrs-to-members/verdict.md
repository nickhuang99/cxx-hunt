# 07-p0704r1-const-ref-qualified-ptrs-to-members — 支持

**Feature**: const&-qualified pointers to members — P0704R1 — ISO C++20 [dcl.mptr]
**Why introduced**: before C++20 forming a pointer to a member function qualified with `const &` (`int (S::*p)() const & = &S::get;`) was ill-formed; P0704R1 permits it, making it possible to take pointers to lvalue-ref-qualified members.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html (P0704R1 row); language/lambda/operator pages; ISO [dcl.mptr]

## 穿透性用例 (case.cpp)
- int (S::*)() const & = &S::get; int (S::*)() & = &S::rget; int (S::*)() && = &S::moveget; called on const S& / S / S{}

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `0d2c1682d52fc67fc60c322afb429620` |

Stdout (all three identical): `p1=5 p2=10 p3=15\n`

Negative: neg_nonconst_ref_qualified.cpp: calling a `&&`-qualified member-function pointer on an lvalue — rejected by all three (1/1/1).

FTM: (no FTM macro for P0704R1)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 0d2c1682d52fc67fc60c322afb429620); negative cases rejected by all three.
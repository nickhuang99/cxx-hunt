# 05-p0683r1-default-member-init-bit-fields — 支持

**Feature**: Default member initializers for bit-fields — P0683R1 — ISO C++20 [class.bit]
**Why introduced**: bit-field members may carry a default member initializer (`int a : 3 = 1;`) so an object of the class can be default-initialized without every bit-field being explicitly assigned.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/bit_field.html (default member initializer for bit-fields since C++20)

## 穿透性用例 (case.cpp)
- struct B{ int a:3 = 1; unsigned b:5 = 31; unsigned c = 9; } — B{} uses all NSDMI, B{2,3} aggregate init overrides, struct D with a bit-field default and a non-default bit-field D{}

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `b265b754b2e6cf3d243acccd8331219b` |

Stdout (all three identical): `b=1,31,9 b2=2,3,9 sizeof=8\nd=6,0\n`

FTM: (no FTM macro)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 b265b754b2e6cf3d243acccd8331219b).
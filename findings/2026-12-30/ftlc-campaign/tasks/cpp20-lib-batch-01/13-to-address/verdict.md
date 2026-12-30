# 13-to-address — 支持

**Feature**: Utility to convert a pointer to a raw pointer (FTM)* — P0653R2
**Why introduced**: P0653R2 adds std::to_address so a raw pointer can be recovered from any pointer-like object (fancy pointers, smart/iterator adaptors) — the missing inverse of pointer arithmetic.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/to_address.html

## 穿透性用例
- `case.cpp`: std::to_address on a raw array (decay), on a raw pointer, on a user fancy-pointer class with operator->, and on a null pointer (must return nullptr).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `1 2 3 null=1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.

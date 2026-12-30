# 01-std-endian — DIFF

**Feature**: std::endian (FTM)* — P0463R1
**Why introduced**: P0463R1 makes the endianness of scalar types queryable at run time as a scoped enumeration std::endian (little/big/native) in <bit>, so code can branch on target endianness without macros.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/endian.html

## 穿透性用例
- `case.cpp`: std::endian is an enumeration, `little != big`, `native == little` on x86-64, scoped (not convertible to int per the trait).
- `min_endian_to_int.cpp` (DIFF minimal repro): `int x = std::endian::little;` — [dcl.enum] E2: a scoped enumeration is NOT implicitly convertible to int.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_endian_to_int.cpp | 1/None | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `native_little=1 little_ne_big=1 scoped=1`

**Verdict: DIFF** — see result.txt for exact per-compiler stderr first line + md5s.

# 11-nodiscard-std — 支持

**Feature**: [[nodiscard]] in the standard library — P0600R1
**Why introduced**: P0600R1 marks non-default-literal library functions (size(), empty(), etc.) [[nodiscard]] so discarding their return value warns.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html

## 穿透性用例
- `case.cpp`: uses the return values of vector::empty, string::empty and map::empty normally (values correct).
- Attribute check (on the fly): compiling `v.empty(); s.empty();` with -Werror=unused-result makes ALL THREE fail with a nodiscard diagnostic (ftlc prints `declared with attribute 'nodiscard'`), and -Wunused-result alone makes all three warn — so the attribute is genuinely applied.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `e=0 s=0 me=0`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.

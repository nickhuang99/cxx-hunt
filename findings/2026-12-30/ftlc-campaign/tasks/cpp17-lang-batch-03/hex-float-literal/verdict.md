# Hexadecimal floating-point literals (FTM) — P0245R1 — 判定：DIFF

- feature: `Hexadecimal floating-point literals (FTM)*`  paper: P0245R1
- 依据文档: cppreference `language/floating_literal.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/floating_literal.html`："hexadecimal-floating-point-literal: hexadecimal-prefix hexadecimal-fractional-constant binary-exponent-part floating-point-suffix(opt)"，"The exponent is never optional for hexadecimal floating-point literals"）；ISO `[lex.fcon]`（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.fcon.html`：hexadecimal-floating-point-literal 文法必须含 binary-exponent-part `p/P`）
- 为什么引入: 精确写 IEEE-754 二进制浮点常量（与 C99 strtod 一致），避免十进制字面量二次舍入。

## 正向用例（case.cpp）
`0x1p3 / 0x1.8p1 / 0x.8p1 / 0X1P-2 / 0x1.8p2f / 0x1p4L` + 数值断言。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `469dfb3be7f2907e7104787933e26f07`（`8 3 1 1 6 16 1`）。
探针 `0x1.0000000000001p0` 的位模式、`0x1p-1074`、`0x1p200`（float 溢出为 0）三方一致 → 核心功能**支持**。
ftlc feature-test 宏 `__cpp_hex_float 201603L` 三方都有。

## 负向用例（min/min.cpp）→ DIFF
`int main(){ double d = 0x1.8; return (int)d; }`（缺 `p` 指数，按 [lex.fcon] 不是合法字面量）
- gcc 16.2.0: rc=1 `error: hexadecimal floating constants require an exponent`
- clang 23.1.7: rc=1 `error: hexadecimal floating literal requires an exponent`
- ftlc 0.5.5: rc=0（无报错），把 `0x1.8` 当作 1.5，运行 rc=1（(int)1.5）
同类放宽（ftlc 全部 rc=0）：`0x1p`（ftlc 只发 warning `exponent has no digits`）、`0x.p0`、`0x.p`、`0x1.8p2q`（垃圾后缀）。gcc 拒、clang `0x1.8p2q` 收但前三种拒；三者共同拒的就属 DIFF。
c++23 下复测：gcc/clang 仍拒，ftlc 仍 rc=0（非 -std=c++17 特例）。
查重：GitHub search `repo:rysana-os/ftlc hexadecimal in:title`=0、`hex+literal in:title`=0、`0x1`=0、`exponent in:title`=0。issue 草稿见 `issue-draft.md`。

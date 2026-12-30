# 09-variant-size — 支持

**Feature**: utility/variant/variant size (utility/variant/variant size)
**Paper**: P0088R3

## 为什么引入（why）
P0088R3：variant_size / variant_size_v<V> 取 variant 的 alternative 个数（含 cv 特化）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant/variant_size.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 6436e14eb260 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。

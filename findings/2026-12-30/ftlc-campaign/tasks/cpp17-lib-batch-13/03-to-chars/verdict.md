# 03-to-chars — 支持

**Feature**: utility/to chars (utility/to chars)
**Paper**: P0067R5

## 为什么引入（why）
P0067R5：std::to_chars 无 locale、不分配、无异常的数值→字符转换（整数任意进制 + 浮点 shortest/fixed/scientific/hex）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/to_chars.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 7a9b1cb22669 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。

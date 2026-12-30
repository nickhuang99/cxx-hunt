# 20-bad-any-cast — 支持

**Feature**: utility/any/bad any cast (utility/any/bad any cast)
**Paper**: P0220R1

## 为什么引入（why）
P0220R1/P0032R3：std::bad_any_cast 是 any_cast<T> 值形式失配时抛出的异常（派生自 std::bad_cast）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any/bad_any_cast.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 9f0fd6ec84c5 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。

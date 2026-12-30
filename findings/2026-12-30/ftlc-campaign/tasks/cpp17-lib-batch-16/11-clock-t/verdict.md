# 11-clock-t — 支持

**Feature**: std::clock_t
**Paper / std**: <ctime> (C++17 重纳入 std)

## 为什么引入（why）
C++17 把 C 库 typedef clock_t 纳入 std::。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 891c21d59b56 |

**Verdict: 支持** — 三方一致（is_integral、与 ::clock_t 同型、size=8 signed=1）。

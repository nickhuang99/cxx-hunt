# 13-identifier-with-special-meaning-module — 支持

**Feature**: C++ identifier with special meaning: module (since C++20)
**Page**: identifier with special meaning/module

## 为什么看这页（why）
module keyword is C++20: a variable named module is valid in C++11 and is NOT a keyword

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/identifier_with_special_meaning/module.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 8562b867ad6b |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 8562b867ad6b）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

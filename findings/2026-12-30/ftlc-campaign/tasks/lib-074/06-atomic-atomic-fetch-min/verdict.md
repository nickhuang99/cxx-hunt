# 06-atomic-atomic-fetch-min — 拒绝

**Feature**: std::atomic_fetch_min, std::atomic_fetch_min_explicit
**Page**: atomic/atomic fetch min

## 为什么看这页（why）
P0497R2? (atomic_fetch_min was in C++26? check) probe for availability under -std=c++11

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_fetch_min.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 1 | 1 | 1 | gcc=None clang=None ftlc=None | gcc='' ftlc='' |

**Verdict: 拒绝** — case.cpp 三方一致拒绝（cc=1/1/1）；该页成员/实体在 -std=c++11 下不可用，属标准版本或标准约束要求，非编译器缺陷。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

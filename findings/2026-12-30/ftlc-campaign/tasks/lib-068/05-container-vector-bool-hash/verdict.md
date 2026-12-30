# 05-container-vector-bool-hash — 支持

**Feature**: std::hash<std::vector<bool>>
**Page**: container/vector bool/hash

## 为什么看这页（why）
hash of vector<bool> exists (C++11? tag: [vector.bool.hash]?) — probe whether the specialization is provided in -std=c++11 (it is since C++11 per cppreference; removed C++20 marked deprecated...)

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector_bool/hash.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 5d5a2bac2daf |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 5d5a2bac2daf）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

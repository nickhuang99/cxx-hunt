# 12-utility-tuple-get — DIFF

**Feature**: std::get(std::tuple)
**Page**: utility/tuple/get

## 为什么看这页（why）
C++11 tuple get by index (get<T> by type is C++14); tie unpacking

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/get.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 88efd23f0e46 |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='2.5\n'）→ DIFF，见 dedup-search.txt / issue-draft.md

**Verdict: DIFF** — case 正例（get<0>/tie）三方一致；probe repro_min（std::get<T>(tuple)，C++14 N3421）在 -std=c++11 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 2.5) → 新候选 issue-draft.md

ISO/cppreference：N3421 (C++14 std::get<T>); cppreference utility/tuple/get (overload (2) since C++14)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

# 13-utility-pair-get — DIFF

**Feature**: std::get(std::pair)
**Page**: utility/pair/get

## 为什么看这页（why）
C++11 get(pair) by index and by type

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/pair/get.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 1c7e786f639c |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='2.5\n'）→ DIFF，见 dedup-search.txt / issue-draft.md

**Verdict: DIFF** — case 正例（get<0>/get<1>）三方一致；probe repro_min（std::get<T>(pair)，C++14 N3421）在 -std=c++11 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 2.5) → 同 tuple/get 候选（同一 N3421 缺陷面），见其 issue-draft.md

ISO/cppreference：N3421 (C++14 std::get<T>); cppreference utility/pair/get (overload (2) since C++14)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

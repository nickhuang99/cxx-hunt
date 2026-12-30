# 03-thread-shared-mutex — DIFF

**Feature**: std::shared_mutex
**Page**: thread/shared mutex

## 为什么看这页（why）
C++17 shared_mutex under -std=c++11: must be absent (unless FTM guard)

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_mutex.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 1 | 1 | 0 | gcc=None clang=None ftlc=0 | gcc='' ftlc='v=1\n' |

反例/越界探针：
- repro_min.cpp：gcc_cc=1 clang_cc=1 ftlc_cc=0（ftlc run=0，out='ok\n'）→ DIFF，见 dedup-search.txt / issue-draft.md

**Verdict: DIFF** — case 直接 DIFF：gcc/clang 拒（std::shared_mutex 是 C++17，-std=c++11 无 <shared_mutex>）、ftlc 接受(0 并运行 v=1) → 新候选 issue-draft.md（版本门缺失）

ISO/cppreference：P0152R1 (<shared_mutex>, C++17); cppreference thread/shared_mutex (since C++17)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

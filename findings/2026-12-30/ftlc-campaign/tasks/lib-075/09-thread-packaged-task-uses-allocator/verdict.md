# 09-thread-packaged-task-uses-allocator — DIFF

**Feature**: std::uses_allocator<std::packaged_task>
**Page**: thread/packaged task/uses allocator

## 为什么看这页（why）
C++11 uses_allocator<packaged_task> trait

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/packaged_task/uses_allocator.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | gcc='t=1 f=1\n' ftlc='t=0 f=0\n' |

反例/越界探针：
- repro_min.cpp：gcc_cc=0 clang_cc=0 ftlc_cc=0（ftlc run=0，out='t=0\n'）→ DIFF，见 dedup-search.txt / issue-draft.md

**Verdict: DIFF** — case 直接 DIFF（编译都过，run 输出不同）：gcc/clang t=1 f=1、ftlc t=0 f=0 → std::uses_allocator<std::packaged_task<R>, Alloc> 的 true_type 特化在 -std=c++11 下缺失（C++11 存在、C++17 移除）→ 新候选 issue-draft.md

ISO/cppreference：C++11 [futures.task] / cppreference thread/packaged_task/uses_allocator: specialization : true_type, since C++11 (removed in C++17)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

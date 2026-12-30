# 12-stack-deduction-guides — DIFF

**Feature**: Deduction guides (container/stack/deduction guides)
**Paper**: P0433R2

## 为什么引入（why）
P0433R2：stack 的 (1) stack(Container)、(2) stack(Container,Alloc) 为 C++17；迭代器对指南为 C++23。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/deduction_guides.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：guides (1) stack(Container)、(2) stack(Container,Alloc) + deque 容器 + static_assert
边界/反例：neg1.cpp 三方全拒（见 result.txt）；probe_from_range.cpp = C++23 P1206R7 from_range 推导指南探针（-std=c++17 下应被拒）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 d18959fc56c3 |
| neg1.cpp | 1 | 1 | 1 | same md5 - |
| probe_from_range.cpp | 1 | 1 | 0 | same md5 - |
| probe_iter_pair.cpp | 1 | 1 | 0 | DIFF |
| probe_iter_pair_alloc.cpp | 1 | 1 | 0 | DIFF |

额外探针：probe_iter_pair.cpp / probe_iter_pair_alloc.cpp（cppreference stack 指南 (3)(4) 为 since C++23）——gcc/clang 拒(1/1)、ftlc 接受(0)，同为 C++23 指南泄漏；-std=c++23 下 gcc/clang 均接受(0)并输出 `3 3`（clang 用 libstdc++11 头拒，libstdc++16 头接受）。
**Verdict: DIFF** — case 正例三方一致；probe_from_range/repro_min（C++23 P1206R7 from_range 推导指南）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失（同族 #1371/#1373/#1393）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。

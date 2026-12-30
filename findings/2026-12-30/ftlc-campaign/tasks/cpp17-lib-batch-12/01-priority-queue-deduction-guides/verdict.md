# 01-priority-queue-deduction-guides — DIFF

**Feature**: Deduction guides (container/priority queue/deduction guides)
**Paper**: P0433R2 + LWG3506

## 为什么引入（why）
P0433R2 为容器适配器补 CTAD 推导指南；LWG3506 给 C++17 补上 (It,It,Alloc) 与 (It,It,Comp,Alloc)。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority_queue/deduction_guides.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：guides (1)(2)(3) 六种形式 + static_assert 推导类型 + 运行时 min-heap/max-heap/rvalue-iter top
边界/反例：neg1.cpp 三方全拒（见 result.txt）；probe_from_range.cpp = C++23 P1206R7 from_range 推导指南探针（-std=c++17 下应被拒）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 7261e564a0fb |
| neg1.cpp | 1 | 1 | 1 | same md5 - |
| probe_from_range.cpp | 1 | 1 | 0 | same md5 - |
| probe_lwg3506_4.cpp | 1 | 1 | 1 | same md5 - |
| probe_lwg3506_5.cpp | 1 | 1 | 1 | same md5 - |

额外探针：probe_lwg3506_4/5.cpp（cppreference priority_queue 指南 (4)(5)，LWG3506 后 C++17）——三方 cc=1（gcc/clang 的 libstdc++ 16.2.0 头缺这两条指南，属 host 头缺口；ftlc 也无 4 参 (It,It,Comp,Alloc) 指南），不记 ftlc DIFF，记 note。
**Verdict: DIFF** — case 正例三方一致；probe_from_range/repro_min（C++23 P1206R7 from_range 推导指南）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失（同族 #1371/#1373/#1393）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。

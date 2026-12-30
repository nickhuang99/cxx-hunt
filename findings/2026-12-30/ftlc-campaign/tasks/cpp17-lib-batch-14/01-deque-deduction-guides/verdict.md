# 01-deque-deduction-guides — DIFF

**Feature**: Deduction guides  (container/deque/deduction guides)
**Paper**: P0433R2 (+P1206R7 leak)

## 为什么引入（why）
P0433R2：为 std::deque 补 C++17 推导指南 (InputIt,InputIt,Alloc=Alloc())→deque<value_type,Alloc> 与 initializer_list；from_range 指南是 P1206R7 (C++23)。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/deduction_guides.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 31f106154c59。

反例/越界探针：
- probe_from_range.cpp / repro_min.cpp：C++23 的 `std::deque d(std::from_range, v)` 指南在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1413（from_range / iterator-pair 指南泄漏，issue 正文列了 priority_queue/unordered_*/stack，deque 同一 __FTL_SEQ_GUIDES 宏族，未列）。
- probe_size_ctor.cpp：`std::deque d(3)`（无任何单参 size 指南）gcc/clang 拒（1/1），ftlc 接受（0，run=1，推断为 deque<int>）。
- probe_size_ctor_all.cpp：同缺陷在 std::vector v(3) / std::list l(3) / std::forward_list f(3) 上同样复现（gcc/clang 1/1，ftlc 0 并运行输出 v=1 d=1 l=1 f=1）→ 新候选，见 dedup-search.txt / issue-draft.md。

注：`std::unordered_map x(0)` 与 `std::set s(0)` 三方皆拒（ftlc cc=1），缺陷只在 sequence 容器。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 31f106154c59 |
| probe_from_range.cpp | 1 | 1 | 0 | DIFF |
| probe_size_ctor.cpp | 1 | 1 | 0 | DIFF |
| probe_size_ctor_all.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 31f106154c59)；probe_from_range/repro_min（C++23 P1206R7 from_range 指南）gcc/clang 拒(1/1)、ftlc 接受(0) → known #1413（同族）；另 probe_size_ctor/probe_size_ctor_all（无指南单参 std::deque d(3)/vector/list/forward_list，C++17 无 size 指南）gcc/clang 拒(1/1)、ftlc 接受(0 并运行 v=1 d=1 l=1 f=1）→ 新候选（查重 0）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

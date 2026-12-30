# 02-unordered-multiset-extract — DIFF

**Feature**: unordered_multiset::extract (container/unordered multiset/extract)
**Paper**: P0083R3

## 为什么引入（why）
P0083R3 node handle：允许取走单个节点（不复制/移动元素）。cppreference unordered_multiset::extract。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/extract.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：extract(key)/extract(pos) 重复键只取一个 + 回插 + 缺失键空句柄 + node_type 移动
边界/反例：neg1.cpp 三方全拒（见 result.txt）；probe_het_extract.cpp = C++23 P2077R3 异构 extract(K&&) 探针（-std=c++17 下应被拒）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 112c55e566fb |
| neg1.cpp | 1 | 1 | 1 | same md5 - |
| probe_het_extract.cpp | 1 | 1 | 0 | same md5 - |

**Verdict: DIFF** — case 正例三方一致；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&) 重载）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。

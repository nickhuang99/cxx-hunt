# 02-unordered-set-extract — DIFF

**Feature**: unordered_set::extract  (container/unordered set/extract)
**Paper**: P0083R3 (+P2077R3 leak)

## 为什么引入（why）
P0083R3 node handle：取走单个节点（不复制/移动元素），可改键后重插；异构 extract(K&&) 是 P2077R3 (C++23)。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_set/extract.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 ffb6f836a9a9；neg1.cpp 三方全拒（1/1/1）。

反例/越界探针：
- probe_het_extract.cpp / repro_min.cpp：带透明 hash/eq 的 `std::unordered_set<std::string,H,E>::extract(std::string_view)`（异构重载是 C++23 P2077R3）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0）→ 已知 #1414（同族，issue 已列 unordered_multiset/unordered_multimap/map）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 ffb6f836a9a9 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_het_extract.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 ffb6f836a9a9)；neg1 三方全拒(1/1/1)；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&)）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1414（issue 列 unordered_multiset/unordered_multimap/map，unordered_set 同族）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

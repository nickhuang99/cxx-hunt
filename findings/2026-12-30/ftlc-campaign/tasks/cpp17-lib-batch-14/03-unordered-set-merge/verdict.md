# 03-unordered-set-merge — DIFF

**Feature**: unordered_set::merge  (container/unordered set/merge)
**Paper**: P0083R3

## 为什么引入（why）
P0083R3 merge：把另一容器的节点 splice 进来（set 只收缺失键）；源 key_type 必须与目标兼容 ([unord.req])。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_set/merge.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 5a4fa60e0518。

反例/越界探针：
- neg1.cpp / repro_min.cpp：`std::unordered_set<int> a{1}; std::unordered_set<long> b{2L}; a.merge(b);` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ merge 模板无约束，已知 #1415（同族，issue 列 unordered_multiset/unordered_multimap/map）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 5a4fa60e0518 |
| neg1.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 5a4fa60e0518)；neg1/repro_min（merge 源 unordered_set<long> key_type 不兼容）gcc/clang 拒(1/1)、ftlc 接受(0) 并真实执行 → known #1415（issue 列 unordered_multiset/unordered_multimap/map，unordered_set 同族）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

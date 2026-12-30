# 11-merge-unordered-multimap — DIFF

**Feature**: merge (container/unordered multimap/merge)
**Paper**: P0083R3

## 为什么引入（why）
merge（unordered_multimap，页第 2 行）：lvalue/rvalue 源、自 merge no-op、从 map 源合并。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/merge.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：merge lvalue/rvalue + 自 no-op + unordered_map 源
边界/反例：neg1.cpp 三方全拒（见 result.txt）；neg1.cpp / probe_merge_keytype.cpp = 源容器 key_type 不同（long vs int）应无 merge 可调用

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 029fdbcc879c |
| neg1.cpp | 1 | 1 | 1 | same md5 - |
| probe_merge_keytype.cpp | 1 | 1 | 0 | DIFF |
| probe_merge_keytype_run.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

额外探针：probe_merge_keytype_run.cpp（unordered_multimap<int,string>.merge(unordered_multimap<long,string>&)）——ftlc 接受且 splice 成功（输出 `1=a 3=three | a=2 b=0`），gcc/clang 拒。
**Verdict: DIFF** — case 正例三方一致；neg1/repro_min（merge 源容器 key_type 不兼容，如 map<int,int>.merge(map<long,int>&) / unordered_multiset<int>.merge(unordered_multiset<long>&)）gcc/clang 拒（1/1）、ftlc 接受（0）并真实执行（map 例：源节点被移动但 int 值未初始化 => 输出 3=0 4=0）→ merge 模板无约束

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。

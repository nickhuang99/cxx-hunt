# 17-unordered-map-insert-range — DIFF

**Feature**: unordered_map::insert_range  (container/unordered map/insert range)
**Paper**: P1206R7

## 为什么引入（why）
P1206R7 (C++23) insert_range(R&&)：容器从 range 插入元素；C++17 只有迭代器对 insert(It,It)。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/insert_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 bdf8ffdb639a（C++17 合法的 `insert(v.begin(), v.end())`）。

反例/越界探针：
- probe_insert_range.cpp / repro_min.cpp：`m.insert_range(v)`（C++23 P1206R7）在 -std=c++17 下 gcc/clang 拒（1/1，`no member named 'insert_range'`），ftlc 接受（0，run=0 probe 输出 `sz=2`）→ insert_range 版本门缺失，新候选，见 dedup-search.txt / issue-draft.md。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 bdf8ffdb639a |
| probe_insert_range.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 bdf8ffdb639a；C++17 迭代器对 insert)；probe_insert_range/repro_min（C++23 P1206R7 unordered_map::insert_range）在 -std=c++17 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 sz=2) → 新候选（查重 0）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

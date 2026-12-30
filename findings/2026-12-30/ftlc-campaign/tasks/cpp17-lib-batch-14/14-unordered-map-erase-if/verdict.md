# 14-unordered-map-erase-if — DIFF

**Feature**: erase_if(std::unordered_map)  (container/unordered map/erase if)
**Paper**: P0458R2

## 为什么引入（why）
P0458R2 (C++20) 同质 erase_if(container&, Pred) 返回删除个数；C++17 无此函数模板。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/erase_if.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 10e2c3fdedd0（C++17 合法的 erase-it 循环）。

反例/越界探针：
- probe_erase_if.cpp / repro_min.cpp：`std::erase_if(m, pred)`（C++20 P0458R2）在 -std=c++17 下 gcc/clang 拒（1/1，`'erase_if' is not a member of 'std'`），ftlc 接受（0，run=0，stdout `n=2 sz=1`）→ 同质 erase_if 版本门缺失，新候选，见 dedup-search.txt / issue-draft.md。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 10e2c3fdedd0 |
| probe_erase_if.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 10e2c3fdedd0；C++17 手写 erase 循环)；probe_erase_if/repro_min（C++20 P0458R2 同质 std::erase_if(unordered_map)）在 -std=c++17 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 n=2 sz=1) → 新候选（查重 0）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

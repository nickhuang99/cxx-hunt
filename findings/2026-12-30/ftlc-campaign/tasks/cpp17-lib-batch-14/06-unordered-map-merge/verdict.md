# 06-unordered-map-merge — DIFF

**Feature**: unordered_map::merge  (container/unordered map/merge)
**Paper**: P0083R3

## 为什么引入（why）
P0083R3 merge：node splice，冲突键留源、rvalue 源、自 merge no-op。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/merge.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 e9363e27e8ab。

反例/越界探针：
- neg1.cpp / repro_min.cpp：`std::unordered_map<int,int> a; std::unordered_map<long,int> b; a.merge(b);` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1415。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 e9363e27e8ab |
| neg1.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 e9363e27e8ab)；neg1/repro_min（merge 源 unordered_map<long,int>）gcc/clang 拒(1/1)、ftlc 接受(0) 并真实执行 → known #1415

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

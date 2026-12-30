# 05-unordered-map-extract — DIFF

**Feature**: unordered_map::extract  (container/unordered map/extract)
**Paper**: P0083R3 (+P2077R3 leak)

## 为什么引入（why）
P0083R3 extract：const_iterator 与 key 重载 + 节点跨容器重插；异构 extract(K&&) 是 C++23 P2077R3。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/extract.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 329851fdf051；neg1.cpp 三方全拒（1/1/1）。

反例/越界探针：
- probe_het_extract.cpp / repro_min.cpp：`std::unordered_map<std::string,int,H,E>::extract(std::string_view)` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0）→ 已知 #1414。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 329851fdf051 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_het_extract.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 329851fdf051)；neg1 三方全拒(1/1/1)；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&)）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1414

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

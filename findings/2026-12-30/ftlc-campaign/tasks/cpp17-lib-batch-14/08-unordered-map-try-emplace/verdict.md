# 08-unordered-map-try-emplace — 支持

**Feature**: unordered_map::try_emplace  (container/unordered map/try emplace)
**Paper**: N4279

## 为什么引入（why）
N4279 try_emplace：键存在时不构造 mapped_type，参数完美转发。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/try_emplace.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 ca5391e084c2（命中不构造 mapped_type、多参转发、move-only mapped、hint 重载）。
neg1.cpp / probe_het_key.cpp：异构 key（C++26）三方全拒（1/1/1）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 ca5391e084c2 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_het_key.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 同 md5 ca5391e084c2；neg1/probe_het_key 三方全拒(1/1/1)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

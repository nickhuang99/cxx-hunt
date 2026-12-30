# 06-container-map-emplace — 支持

**Feature**: std::map::emplace
**Page**: container/map/emplace

## 为什么看这页（why）
C++11 emplace: duplicate key does not construct/insert; returns pair<iterator,bool>

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/emplace.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 三方结果（-std=c++11 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 运行 | 输出 |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | gcc=0 clang=0 ftlc=0 | same md5 01a0d33161f5 |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 输出逐字节一致（md5 01a0d33161f5）。

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。

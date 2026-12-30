# 10-std-formatter-queue — 判定: DIFF

**特性**：std::formatter<std::queue> 可见性 / std::formattable<std::queue<int>, char>（C++23）。**paper**：P2286R8。
**文档**：本地 cppreference cpp/container/queue/formatter.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：规范要求 formatter<queue<...>, CharT> 存在且 queue formattable。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc=clang=0 run=0 md5=68849a28…; DIFF: static_assert(std::formattable<std::queue<int>, char>) fails in ftlc (runtime probe: queue=0 stack=0 pq=0 vs gcc/clang 1) — same root cause as 08 (no adapter formatter specialization, format.hpp:418 primary template only); merge with 08 issue

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。

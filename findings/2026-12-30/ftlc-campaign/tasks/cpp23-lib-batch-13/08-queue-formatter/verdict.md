# 08-queue-formatter — 判定: DIFF

**特性**：std::formatter<std::queue<T, Container, U...>, CharT>（C++23）。**paper**：P2286R8。
**文档**：本地 cppreference cpp/container/queue/formatter.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：C++23 给容器适配器加格式化器：std::format("{}", q) 输出底层容器的 range 格式。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc=clang=0 run=0 md5=ef3069c8…; DIFF: ftlc has NO formatter<std::queue<...>> specialization (no queue/stack/priority_queue formatter in src/rt/prelude/); std::format("{}", queue<int>) fails: incomplete type std::tuple_size<std::queue<int,std::deque<int>>>; repro_min.cpp; new issue-draft + dedup

**判定：DIFF**

**DIFF 说明**：见同目录 repro_min.cpp（最小复现）、issue-draft.md（issue 草稿）、dedup-search.txt（GitHub 查重记录）。

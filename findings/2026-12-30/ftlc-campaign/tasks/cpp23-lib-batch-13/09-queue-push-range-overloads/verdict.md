# 09-queue-push-range-overloads — 判定: 支持

**特性**：push_range 重载集：stack / queue / priority_queue（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/queue/push_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：P1206R7 给三个适配器都加 push_range；约束 container-compatible-range<T>，返回 void。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=42c052b8bc0660d3f7be6e449b4746ec；stack::push_range(ilist/单遍 range/transform_view/空)、static_assert 返回 void、priority_queue::push_range；三方 cc=0 run=0 同输出 stack size=6 top=100 | pq size=3 top=4。

**判定：支持**

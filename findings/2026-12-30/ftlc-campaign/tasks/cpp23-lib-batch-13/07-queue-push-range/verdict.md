# 07-queue-push-range — 判定: 支持

**特性**：std::queue::push_range（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/queue/push_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：适配器没有迭代器/insert；push_range 让任意 range 一次压入队尾（等价逐元素 push）。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=60956f5c350b39df08ffcbb476d86ff0；cppreference 例 push_range(initializer_list{1,3,2,4}) + list{5,6} + 空 vector；FIFO 顺序 1 3 2 4 5 6；顺带 priority_queue::push_range top=5；三方 cc=0 run=0 同输出。

**判定：支持**

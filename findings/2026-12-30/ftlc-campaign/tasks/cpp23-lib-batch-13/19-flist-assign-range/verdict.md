# 19-flist-assign-range — 判定: 支持

**特性**：std::forward_list::assign_range（C++23）。**paper**：P1206R7。
**文档**：本地 cppreference cpp/container/forward_list/assign_range.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/。**为什么引入**：单向链表用 assign_range 替换全部元素（无 size()，用 ranges::distance 校验）。
**环境**：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic。
**口径**：三方统一 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；clang23 用 gcc 16.2.0 libstdc++ 头。复现命令见 cmd.txt；完整矩阵见 result.txt。

**实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0 输出逐字节一致 md5=092fd77b3bd82fd217e650f8f8339ae0；cppreference 例 forward_list{3,1,4} assign_range(list{2,7,1}) + 空 range 清空 + views::iota(10,14) 单遍 range；三方 cc=0 run=0 同输出。

**判定：支持**

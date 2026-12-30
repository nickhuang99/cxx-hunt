# mdspan — 判定: 支持

**特性**：mdspan（container/mdspan）｜ **paper**：P0009R18/P2599R2/P2604R0/P2613R1｜ cppreference: `cppreference en/cpp/container/mdspan.html + mdspan/operator_at.html; draft [mdspan]`。
**为什么引入**：non-owning multidimensional view over a contiguous array (no pointer arithmetic by hand)。
**用例（穿透性）**：dextents<size_t,2> 2x3 over int[6]: operator[i,j] sum=21, rank/extent/size, operator[array] -> 6, extents<int,2,3>::static_extent(0), rank_dynamic, is_unique/is_strided/empty。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9badfeab92b30da292329521a158432d |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 9badfeab92b30da292329521a158432d |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 9badfeab92b30da292329521a158432d |

**备注**：same as cpp23-lib-batch-02 p0009r18-mdspan (positive case); probe md2/md5 confirm mdspan has NO operator() and NO data() member in C++23 (gcc16 rejects both too) — so those are NOT diffs. __cpp_lib_mdspan undefined in ftlc (known #701).
**判定：支持**

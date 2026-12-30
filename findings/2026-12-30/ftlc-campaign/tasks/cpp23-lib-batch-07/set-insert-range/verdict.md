# set-insert-range — 判定: 支持

**特性**：set::insert_range（container/set/insert_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/set/insert_range.html; draft [associative.reqmts] / [container.requirements]`。
**为什么引入**：ranges-aware construction and insertion (insert_range) so ranges can be inserted without begin/end pair。
**用例（穿透性）**：std::set{1,4}.insert_range(vector{2,3,4,5}) -> size 5 (duplicate 4 collapses), then insert_range(list{-1,0}) -> size 7 front=-1。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 538e044b87c456fb6f10dfa9c13a8d48 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 538e044b87c456fb6f10dfa9c13a8d48 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 538e044b87c456fb6f10dfa9c13a8d48 |

**备注**：__cpp_lib_containers_ranges undefined in ftlc vs 202202L in gcc16 (known #701) — so code guarded by the macro takes the fallback path.
**判定：支持**

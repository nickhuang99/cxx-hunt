# flat-map — 判定: 支持

**特性**：flat_map（container/flat_map）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_map.html; draft [flat.map] (flat.map.defn.html)`。
**为什么引入**：sorted unique key-value adaptor storing keys/values in two contiguous containers (cache-friendly map)。
**用例（穿透性）**：flat_map{{2,...},{1,...},{3,...}} + insert/try_emplace/insert_or_assign(1)/duplicate insert -> size 4, inserted=0 for dup, at(1)=ONE, keys() sorted。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9ee1af2566d3a354905da0a99d5a0e2e |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 9ee1af2566d3a354905da0a99d5a0e2e |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 9ee1af2566d3a354905da0a99d5a0e2e |

**备注**：__cpp_lib_flat_map undefined in ftlc (known #701). Note: range-for must use const auto& (ftlc iterator reference is pair<const int&, int&> prvalue) — same as gcc/clang, no DIFF.
**判定：支持**

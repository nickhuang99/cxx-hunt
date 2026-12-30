# flat-set — 判定: 支持

**特性**：flat_set（container/flat_set）｜ **paper**：P1222R4｜ cppreference: `cppreference en/cpp/container/flat_set.html + cpp/header/flat_set.html; draft [flat.set] (flat.set.defn.html)`。
**为什么引入**：cache-friendly sorted unique container adaptor over contiguous storage (<?>vector<?>/<?>deque<?>), replacing node-based set。
**用例（穿透性）**：flat_set{3,1,2,3} collapses duplicates; insert/contains/begin/rbegin/or</<=>/std::move(t).extract() -> extract container of size 2; sorted check via std::is_sorted。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1686624abe623f12229ef833780920ce |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 1686624abe623f12229ef833780920ce |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 1686624abe623f12229ef833780920ce |

**备注**：__cpp_lib_flat_set undefined in ftlc vs 202511L in gcc16 (known #701, not re-reported). lvalue extract() is not in the standard (only &&) — not tested.
**判定：支持**

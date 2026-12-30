# N2670 — Garbage Collection and Reachability-Based Leak Detection (library support)

**判定：DIFF**（gcc=clang 接受并运行；ftlc 编译拒绝 → 候选，见 issue-draft.md；与 #16「按 C++23 编译」的边界见下）

- **规范**：N2670（Minimal Support for Garbage Collection and Reachability-Based Leak Detection）—— C++11 [util.dynamic.safety]（20.6.4），`<memory>` 声明 `pointer_safety`、`get_pointer_safety`、`declare_reachable`、`undeclare_reachable`、`declare_no_pointers`、`undeclare_no_pointers`。cppreference 本地：`memory.html`（Garbage collection support (until C++23)）、`memory/gc/*.html`。
- **为什么引入**：标准化一个（可选实现的）GC 接口：没有 GC 的实现提供 no-op 定义（gcc/clang 均为 no-op），指针安全性枚举 + reachable/pointer 注册用于保守 GC 与泄漏检测。
- **用例**：`case.cpp` —— 6 个 API 全用：`declare_reachable` → `undeclare_reachable` 返回原指针；`declare_no_pointers` / `undeclare_no_pointers`；`get_pointer_safety()` 枚举；打印 `ptr_safety=0 ok=1 val=7`。最小复现 `min_repro.cpp`；另一探针 `probe_pointer_safety.cpp`。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1；gcc/clang run=0 同 md5 2c6005a3e817；ftlc `error: use of undeclared identifier 'declare_reachable'`（最小复现同样 `min_repro.cpp:2:14: error: use of undeclared identifier 'declare_reachable'`；`probe_pointer_safety.cpp` 报 `use of undeclared identifier 'get_pointer_safety'`）。
- **根因**：ftlc 内嵌库 `<memory>` 没有 [util.dynamic.safety]（源码 HEAD 04df8fc `src/rt/prelude/` 中 `pointer_safety`/`declare_reachable` 0 命中）。
- **歧义标注**：ftlc `-std=` 不切换语言版本（`__cplusplus` 恒 202302L，issue #16 jrysana：By design: FTLC compiles C++ as C++23 today）；而 C++23 经 P2186R2 删除了 GC API。所以：在 C++11 要求下是 DIFF（gcc/clang 接受），在 C++23 语义下 ftlc 拒绝是**正确的**（P2186R2 支持已在 cpp23-lang-batch-01/p2186r2-remove-gc 验证）。本条按 epic 口径 `-std=c++11` 判 DIFF 并写 issue-draft，是否提 issue 由 HP 定（可能是 #16「不区分 -std」的又一个表现）。
- **查重**：5 个关键词 0 命中（`dedup.txt`：declare_reachable / pointer_safety / get_pointer_safety / garbage collection / N2670 全 0）。
- **判定：DIFF**（候选；与 #16/-std 设计边界重叠）。

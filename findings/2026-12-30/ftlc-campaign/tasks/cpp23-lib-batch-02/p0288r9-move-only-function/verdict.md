# p0288r9-move-only-function — std::move_only_function (P0288R9)

**判定：支持**

- **规范**：cppreference `utility/functional/move_only_function.html`（本地目录下同名页）；P0288R9。
- **为什么引入**：可存储 move-only 可调用体（捕获 unique_ptr 的 lambda）的 type-erased 函数包装器。
- **正例**：case.cpp：lambda、捕获 unique_ptr、move 后源为空、vector<move_only_function>、默认空、static_assert(noexcept(move)) 与 !is_copy_constructible；三方 cc=0 run_rc=0 md5 338bd717bf17a5a597978eb074a1a157 一致。
- **边界/负例**：static_assert(!is_copy_constructible_v) 三方编译通过。
- **FTM**：`__cpp_lib_move_only_function` = 202110L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。

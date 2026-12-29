# p2186r2-remove-gc — 支持

**判定：支持**

- **规范**：P2186R2（Removing Garbage Collection Support）；cppreference `compiler_support/23.html`（P2186R2）；标准库工作稿已删除 [util.dynamic.safety]（本地 ISO 草案 `cxx-2026-12-02/` 无该节）。
- **为什么引入**：C++98 的 GC API（`std::pointer_safety`、`std::get_pointer_safety`、`std::declare_reachable`、`std::declare_no_pointers` 等）从来没有主流运行时实现，语义空洞；C++23 直接从 `<memory>` 删除。
- **用例**：`case.cpp` 是**正面**用例：C++23 `<memory>` 的普通设施（`unique_ptr`/`shared_ptr`/`weak_ptr`/析构）仍正常。**负面**：`ext_gc_removed.cpp` 用 `std::pointer_safety` / `std::get_pointer_safety()` / `std::declare_reachable(nullptr)`。
- **实测**（-std=c++23 -O0）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc=0，md5 3085a9d1c6c253481643b23186e1f7ac（`up=1 sp=2 wp_use=1 expired=0` / `dtor 2` / `expired_after_reset=1` / `dtor 1`）。
- **负面**：`ext_gc_removed.cpp` gcc_cc=1（`'pointer_safety' is not a member of 'std'`）、ftlc_cc=1（`use of undeclared identifier 'pointer_safety'`）；clang_cc=0 —— **原因是本机 clang 23.1.7 链接的是 `/usr/include/c++/11` 旧 libstdc++ 头**（其 `<memory>` 无 `#if __cplusplus <= 202002L` 守卫，GC 符号仍存在），用 `-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` 等 gcc16 头后 clang_cc=1（`no member named 'pointer_safety' in namespace 'std'`）。即 clang 的 0 是宿主头文件滞后，不是 clang 行为差异；ftlc 与 gcc16 一致拒绝。
- **判定：支持**（ftlc 已移除 GC API，与 gcc 16.2 一致）。

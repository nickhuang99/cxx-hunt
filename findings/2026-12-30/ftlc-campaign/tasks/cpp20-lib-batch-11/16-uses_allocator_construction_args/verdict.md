# 16-uses_allocator_construction_args — uses_allocator_construction_args (P0591R4)

**判定：DIFF**

- **规范**：P0591R4；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/uses_allocator_construction_args.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：P0591R4：统一 uses-allocator 构造参数准备接口（allocator_arg_t 前置 / 尾置 allocator / 无 allocator / pair 特化），供 allocate_shared、scoped_allocator_adaptor 使用。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=1；gcc/clang run=0 输出一致 md5 8ba7a47d5247db91ca016dffc409a774；ftlc 编译失败：`/home/nick/workspace/01a2c5c6-93a8-7050-b492-832ac8721eff/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-11/16-uses_allocator_construction_args/case.cpp:99:14: error: no matching function for call to 'construct_at(std::string*, const char[3], const st`。
- **根因推断**：ftlc 前端对 std::string 构造做专门化：`src/front/parse_init.cpp:77 drop_string_allocator` 只识别 `std::allocator` 模板本身，剩下的实参随后交给 `string_ctor2` → `__ftl_range_assign` 而报错；`scoped_allocator_adaptor` 按 ISO 是 `public Outer` 派生自 std::allocator，可转成 `const allocator_type&`，ISO [string.cons] 允许该构造；内嵌预置库 `src/rt/prelude/alloc_containers.hpp:1396` 的 `__ftl_astring(const C* s, const A& a = A())` 本身存在该构造。属 ftlc 前端/内嵌库镜像缺实现路径，不是标准差异。最小复现 `repro_min.cpp`；查重 `dedup-search.txt`；`issue-draft.md`。
- **FTM**：__cpp_lib_to_address=201711L __cpp_lib_destroying_delete=201806L (ftlc); gcc/clang 另有 __cpp_lib_raw_memory_algorithms=201606L __cpp_lib_constexpr_dynamic_alloc=201907L; ftlc 缺这两个 → known #701 不重复报
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0wsJri

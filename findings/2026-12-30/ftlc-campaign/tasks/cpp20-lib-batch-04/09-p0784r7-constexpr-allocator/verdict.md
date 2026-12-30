# 09-p0784r7-constexpr-allocator — constexpr std::allocator and related utilities (FTM)*

**判定：支持**

- **规范**：P0784R7；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator.html ; memory/construct_at.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：常量求值中允许 new/delete、constexpr allocator、construct_at/destroy_at/allocate/deallocate。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**static_assert：constexpr allocator.allocate/construct_at/destroy_at/deallocate 求和 60；constexpr new int[]/delete[] 与 new int(5)/delete 求和 10；allocator_traits::allocate/construct/destroy/deallocate 常量求值；is_always_equal=1；三方 md5 076e563b2a51。n09neg（constexpr new 未 delete）：三方同样 cc=0 run=1（UB 路径一致）。**
- **FTM**：无独立 __cpp_lib_ 宏（P0784R7 的 FTM 属 __cpp_lib_constexpr_dynamic_alloc 类，三方 -dM 均未列，不计）
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 076e563b2a514eb1026b11a89a2470fa (60 10 1 1\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh

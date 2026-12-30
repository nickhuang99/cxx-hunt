# 02-ranges-uninitialized_copy — ranges::uninitialized_copy (P0896R4)

**判定：支持**

- **规范**：P0896R4；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/ranges/uninitialized_copy.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：P0896R4 One Ranges Proposal：ranges 版 uninitialized_copy，返回 {in,out} 结果，部分构造/异常时可知实际消耗范围。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 3118c674cd22101f239509a79aeebac9，输出 `'in_end=1 out_end=1 n=3|s0=alpha|s1=beta|s2=gamma|empty_in=1 empty_out=1|partial in=2 out=2 ctor=9 vals=1,2|short_in=1 out=1|'`。
- **FTM**：__cpp_lib_to_address=201711L __cpp_lib_destroying_delete=201806L (ftlc); gcc/clang 另有 __cpp_lib_raw_memory_algorithms=201606L __cpp_lib_constexpr_dynamic_alloc=201907L; ftlc 缺这两个 → known #701 不重复报
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0wsJri

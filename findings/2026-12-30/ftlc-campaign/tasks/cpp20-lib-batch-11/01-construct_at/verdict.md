# 01-construct_at — construct_at (P0784R7)

**判定：支持**

- **规范**：P0784R7；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/construct_at.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：P0784R7：让 constexpr 容器能在常量求值里构造/析构对象；std::construct_at 是常量求值可用的 placement-new。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 8e1f8855068206f851cba4709d6c73f8，输出 `'ce=35|alive=1 v=7|alive_after=0|arr_ok=1 arr=0 0|str=construct_at len=12|'`。
- **FTM**：__cpp_lib_to_address=201711L __cpp_lib_destroying_delete=201806L (ftlc); gcc/clang 另有 __cpp_lib_raw_memory_algorithms=201606L __cpp_lib_constexpr_dynamic_alloc=201907L; ftlc 缺这两个 → known #701 不重复报
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0wsJri

# 06-ranges-destroy — ranges::destroy (P0896R4)

**判定：支持**

- **规范**：P0896R4；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/ranges/destroy.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：P0896R4：range 版 destroy（noexcept，since C++20 constexpr），返回尾迭代器。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 ddc66a830a4c701ac87c3fbf62f7be3e，输出 `'alive0=4|ret_end=1 alive1=1|rng_ret=1 alive2=0|empty_ret=1 alive3=0|vec_alive=1|'`。
- **FTM**：__cpp_lib_to_address=201711L __cpp_lib_destroying_delete=201806L (ftlc); gcc/clang 另有 __cpp_lib_raw_memory_algorithms=201606L __cpp_lib_constexpr_dynamic_alloc=201907L; ftlc 缺这两个 → known #701 不重复报
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0wsJri

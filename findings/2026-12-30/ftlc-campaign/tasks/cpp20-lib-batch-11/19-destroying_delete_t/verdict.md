# 19-destroying_delete_t — destroying_delete_t (P0722R3)

**判定：支持**

- **规范**：P0722R3；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/destroying_delete_t.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **为什么引入**：P0722R3：允许类专属 operator delete 成为 destroying delete——编译器在其中不先调用析构函数，由 operator delete 拿活对象自行销毁并决定大小。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 09e96c4e8293f0e258b2eef507adb150，输出 `'is_empty=1 is_same=1|before dtor=0|destroying delete called tag=1|after dtor=2|ok|'`。
- **FTM**：__cpp_lib_to_address=201711L __cpp_lib_destroying_delete=201806L (ftlc); gcc/clang 另有 __cpp_lib_raw_memory_algorithms=201606L __cpp_lib_constexpr_dynamic_alloc=201907L; ftlc 缺这两个 → known #701 不重复报
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0wsJri

# 09-ranges-iter_swap — std::ranges::iter_swap — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::ranges::iter_swap（C++20 行）
- **page**：cppreference `cpp/iterator/ranges/iter_swap`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/ranges/iter_swap.html）；规范/提案：P0896R4 (ranges) C++20
- **为什么引入**：C++20 的迭代器交换定制点（CPO），支持代理引用、move-only 类型和 ADL 定制。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 09-ranges-iter_swap-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=b7a947d17f3077b046c8db89f8cc13ce out=str=cba|bits=01|mo=21|adl=1,43|self=c|view=ac|~
   gcc   run_rc=0 md5=b7a947d17f3077b046c8db89f8cc13ce out=str=cba|bits=01|mo=21|adl=1,43|self=c|view=ac|~
   clang run_rc=0 md5=b7a947d17f3077b046c8db89f8cc13ce out=str=cba|bits=01|mo=21|adl=1,43|self=c|view=ac|~
```
- **依据/备注**：case.cpp 测 string/vector<bool> 代理/move-only unique_ptr/ADL 定制/自身交换/view 路径；三方输出一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

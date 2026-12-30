# 13-ranges-next — std::ranges::next — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::ranges::next（C++20 行）
- **page**：cppreference `cpp/iterator/ranges/next`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/ranges/next.html）；规范/提案：P0896R4 C++20
- **为什么引入**：约束版本的 next：进 n 步，带 bound 时夹在 bound 处。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 13-ranges-next-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=c84de8cb431b30b816bb3233f443c53f out=n1=20|n2=30|nb=30|cl=1|neg=20|fl=1|cxp=4|~
   gcc   run_rc=0 md5=c84de8cb431b30b816bb3233f443c53f out=n1=20|n2=30|nb=30|cl=1|neg=20|fl=1|cxp=4|~
   clang run_rc=0 md5=c84de8cb431b30b816bb3233f443c53f out=n1=20|n2=30|nb=30|cl=1|neg=20|fl=1|cxp=4|~
```
- **依据/备注**：case.cpp 测默认/带 n/bound/clamp/负 n 后退/forward_list bound/constexpr；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

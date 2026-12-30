# 12-ranges-prev — std::ranges::prev — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::ranges::prev（C++20 行）
- **page**：cppreference `cpp/iterator/ranges/prev`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/ranges/prev.html）；规范/提案：P0896R4 C++20
- **为什么引入**：约束版本的 prev：双向迭代器退 n 步，带 bound 时夹在 bound 处。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 12-ranges-prev-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=f5039fa47a0273abc82372e11c1f4f2f out=p1=40|p2=30|pb=20|cl=40|cl2=20|neg=30|list=2|cxp=3|~
   gcc   run_rc=0 md5=f5039fa47a0273abc82372e11c1f4f2f out=p1=40|p2=30|pb=20|cl=40|cl2=20|neg=30|list=2|cxp=3|~
   clang run_rc=0 md5=f5039fa47a0273abc82372e11c1f4f2f out=p1=40|p2=30|pb=20|cl=40|cl2=20|neg=30|list=2|cxp=3|~
```
- **依据/备注**：case.cpp 测默认/带 n/带 bound/clamp/负 n 前进/list/constexpr；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

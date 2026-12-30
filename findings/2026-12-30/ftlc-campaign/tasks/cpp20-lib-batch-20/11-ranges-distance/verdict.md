# 11-ranges-distance — std::ranges::distance — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::ranges::distance（C++20 行）
- **page**：cppreference `cpp/iterator/ranges/distance`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/ranges/distance.html）；规范/提案：P0896R4 C++20 (LWG 3392/3664)
- **为什么引入**：约束版本的 distance：sized_range 常数时间，否则线性遍历。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 11-ranges-distance-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=ae82e291a0f03bab8ce18ac6119f901b out=vec=5|it=5|fl=3|list=4|sent=4|empty=0|sub=-3|~
   gcc   run_rc=0 md5=ae82e291a0f03bab8ce18ac6119f901b out=vec=5|it=5|fl=3|list=4|sent=4|empty=0|sub=-3|~
   clang run_rc=0 md5=ae82e291a0f03bab8ce18ac6119f901b out=vec=5|it=5|fl=3|list=4|sent=4|empty=0|sub=-3|~
```
- **依据/备注**：case.cpp 测 vector（sized）、iterator 对、forward_list、list、不同 sentinel 类型、空范围、负距离；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

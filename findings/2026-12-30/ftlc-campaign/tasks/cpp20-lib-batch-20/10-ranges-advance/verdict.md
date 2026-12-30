# 10-ranges-advance — std::ranges::advance — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::ranges::advance（C++20 行）
- **page**：cppreference `cpp/iterator/ranges/advance`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/ranges/advance.html）；规范/提案：P0896R4 C++20
- **为什么引入**：约束版本的 advance，支持负距离与边界 sentinel，正向迭代器负数距离有断言。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 10-ranges-advance-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=dc7aec9c8fe090b8f66fbb6eeaa73efb out=pos=40|neg=20|bound=1,|clamp=0|sent=1|cxp=3|~
   gcc   run_rc=0 md5=dc7aec9c8fe090b8f66fbb6eeaa73efb out=pos=40|neg=20|bound=1,|clamp=0|sent=1|cxp=3|~
   clang run_rc=0 md5=dc7aec9c8fe090b8f66fbb6eeaa73efb out=pos=40|neg=20|bound=1,|clamp=0|sent=1|cxp=3|~
```
- **依据/备注**：case.cpp 测随机访问正负、forward bound、clamp 到 begin、advance 到 sentinel、constexpr 可用；三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

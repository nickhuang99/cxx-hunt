# 14-size-ssize — std::size / std::ssize — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::size / std::ssize（C++20 行）
- **page**：cppreference `cpp/iterator/size`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/size.html）；规范/提案：P1227R2 (ssize) C++20
- **为什么引入**：ssize 返回带符号大小（有符号比较避免无符号下溢）；size 精确返回无符号大小。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 14-size-ssize-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=e39c32c1bcd6e0552366f2cdf25fb0f1 out=sz=7,5,3,6|ssz=7,5,3,6|types=1|signed=true|cxp=4|~
   gcc   run_rc=0 md5=e39c32c1bcd6e0552366f2cdf25fb0f1 out=sz=7,5,3,6|ssz=7,5,3,6|types=1|signed=true|cxp=4|~
   clang run_rc=0 md5=e39c32c1bcd6e0552366f2cdf25fb0f1 out=sz=7,5,3,6|ssz=7,5,3,6|types=1|signed=true|cxp=4|~
-- 14-size-ssize-neg_case : gcc_cc=1 clang_cc=1 ftlc_cc=1
   ftlc  log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/14-size-ssize/neg_case.cpp:5:12: error: no matching function for call to 'size(int*)'
   gcc   log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/14-size-ssize/neg_case.cpp:5:21: error: no matching function for call to 'size(int*&)'
   clang log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/14-size-ssize/neg_case.cpp:5:12: error: no matching function for call to 'size'
```
- **依据/备注**：case.cpp 测数组/vector/array/char 数组的 size 与 ssize、返回类型 static_assert、signed 性、constexpr；另附 neg_case（std::size(int*) 必须不被接受，三方均拒）。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

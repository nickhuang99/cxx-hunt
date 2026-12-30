# 01-unique_ptr-non-member — std::unique_ptr non-member functions (operator<< C++20; operator<=> C++20) — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::unique_ptr non-member functions (operator<< C++20; operator<=> C++20)（C++20 行）
- **page**：cppreference `cpp/memory/unique_ptr`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/unique_ptr.html）；规范/提案：P1614R2 (<=> for unique_ptr), P1423R3/P0758-style operator<< (N4056)
- **为什么引入**：C++20 给 unique_ptr 增加 operator<=>（替换 < <= > >=）与 operator<<（流输出），使 unique_ptr 可排序、可打印。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 01-unique_ptr-non-member-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=763008ae47845ea052dd2adf307c0c13 out=lt=1111|gt=11|shift=true|shift_null=true|null=truetruefalsefalse|arr=true|cust=true|~
   gcc   run_rc=0 md5=763008ae47845ea052dd2adf307c0c13 out=lt=1111|gt=11|shift=true|shift_null=true|null=truetruefalsefalse|arr=true|cust=true|~
   clang run_rc=0 md5=763008ae47845ea052dd2adf307c0c13 out=lt=1111|gt=11|shift=true|shift_null=true|null=truetruefalsefalse|arr=true|cust=true|~
```
- **依据/备注**：case.cpp 覆盖 <=>/== /!=/nullptr 比较、数组特化、自定义 deleter 异构比较、operator<< 输出（非空/空）；三方输出完全一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

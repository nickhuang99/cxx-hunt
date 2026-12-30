# 04-nothrow — std::nothrow_t / std::nothrow — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::nothrow_t / std::nothrow（C++20 行）
- **page**：cppreference `cpp/memory/new/nothrow`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/nothrow.html）；规范/提案：LWG 2510 (explicit default ctor)
- **为什么引入**：区分抛出与不抛出的 operator new 重载；nothrow 标签类型。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 04-nothrow-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=dcfaf7d874fb0d712770a1828f967f7d out=default=true|nothrow_dc=true|empty=true|alloc=7|big_null=true|raw=true|~
   gcc   run_rc=0 md5=dcfaf7d874fb0d712770a1828f967f7d out=default=true|nothrow_dc=true|empty=true|alloc=7|big_null=true|raw=true|~
   clang run_rc=0 md5=dcfaf7d874fb0d712770a1828f967f7d out=default=true|nothrow_dc=true|empty=true|alloc=7|big_null=true|raw=true|~
-- 04-nothrow-case_neg : gcc_cc=1 clang_cc=1 ftlc_cc=1
   ftlc  log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/04-nothrow/case_neg.cpp:5:18: error: cannot convert 'int' to 'std::nothrow_t' in initialization
   gcc   log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/04-nothrow/case_neg.cpp:5:22: error: conversion from 'int' to non-scalar type 'std::nothrow_t' requested
   clang log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/04-nothrow/case_neg.cpp:5:18: error: no viable conversion from 'int' to 'std::nothrow_t'
```
- **依据/备注**：case.cpp 测默认构造/空类/explicit 转换阻断/new(nothrow) 分配/超大分配返回 nullptr（不抛）/operator new(nothrow)/aligned nopers; 另附负向探针（copy-init 必须失败，三方均拒）。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

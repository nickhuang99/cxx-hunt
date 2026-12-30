# 03-pointer_traits-pointer_to — std::pointer_traits<T*>::pointer_to (constexpr since C++20) — `-std=c++20 -O0`

**判定：支持**

- **feature**：std::pointer_traits<T*>::pointer_to (constexpr since C++20)（C++20 行）
- **page**：cppreference `cpp/memory/pointer_traits/pointer_to`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/pointer_traits/pointer_to.html）；规范/提案：C++20 中 pointer_to 对 T* 特化变为 constexpr（P0784R7 constexpr 化）
- **为什么引入**：让 pointer_traits<T*>::pointer_to 可在常量表达式中使用；非特化版本转发到 Ptr::pointer_to。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 03-pointer_traits-pointer_to-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=c04fe1de60e6c5a621ad0870dbd2983d out=cxp=1|fancy=9|nopt=0|haspt=1|noex=1|~
   gcc   run_rc=0 md5=c04fe1de60e6c5a621ad0870dbd2983d out=cxp=1|fancy=9|nopt=0|haspt=1|noex=1|~
   clang run_rc=0 md5=c04fe1de60e6c5a621ad0870dbd2983d out=cxp=1|fancy=9|nopt=0|haspt=1|noex=1|~
-- 03-pointer_traits-pointer_to-neg_case : gcc_cc=1 clang_cc=1 ftlc_cc=1
   ftlc  log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/03-pointer_traits-pointer_to/neg_case.cpp:7:46: error: no member named 'pointer_to' in 'std::pointer_traits<NoPointerTo>'
   gcc   log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/03-pointer_traits-pointer_to/neg_case.cpp:7:46: error: 'pointer_to' is not a member of 'std::pointer_traits<NoPointerTo>'
   clang log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/03-pointer_traits-pointer_to/neg_case.cpp:7:46: error: no member named 'pointer_to' in 'std::pointer_traits<NoPointerTo>'
```
- **依据/备注**：case.cpp 测 constexpr 可用（static_assert）、Fancy 指针转发、无 pointer_to 的 SFINAE 检出、noexcept；另附 neg_case.cpp（无 pointer_to 时必须编译报错，三方均拒）。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

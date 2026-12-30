# 13-atomic_flag_member_test — atomic_flag::test

**判定：支持**

- **feature**：atomic_flag::test · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag/test
- **规范**：cppreference `cpp/atomic/atomic_flag/test.html`；ISO 草案 `atomics.flag.html` [atomics.flag]（`bool test(memory_order = memory_order::seq_cst) const volatile noexcept;` + const 重载）。
- **为什么引入**：C++20 前 atomic_flag 不可读；test 原子读标志值（按给定内存序），配合 wait 使用。
- **用例**：`case.cpp` — 默认 clear：test()=0、test(acquire)=0；test_and_set：test(seq_cst)=1；clear：test(relaxed)=0；const 引用上 const 重载 test()=0。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 6ec4df8f10ee33643cb6ea4e7970e8d6：`a=0 b=0 c=1 d=0 cf=0|`
- **FTM**：`__cpp_lib_atomic_flag_test` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

# 05-atomic_flag_test_explicit — std::atomic_flag_test / std::atomic_flag_test_explicit (FTM)*

**判定：支持**

- **feature**：atomic_flag_test / atomic_flag_test_explicit · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag_test
- **规范**：cppreference `cpp/atomic/atomic_flag_test.html`（Feature-test macro `__cpp_lib_atomic_flag_test` 201907L）；ISO 草案 [atomics.syn]、[atomics.flag]。
- **为什么引入**：C++20 前 atomic_flag 不可读（只能 test_and_set）；新增 test/test_explicit 原子读标志值，配合 wait。
- **用例**：`case.cpp` — 初始 `atomic_flag_test_explicit(&f, seq_cst)` 返回 0；test_and_set 后 acquire 读返回 1；clear 后 relaxed 读返回 0。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 b968f608b1b8cd59df295bd824d8f284：`a=0 b=1 c=0|`
- **FTM**：`__cpp_lib_atomic_flag_test` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

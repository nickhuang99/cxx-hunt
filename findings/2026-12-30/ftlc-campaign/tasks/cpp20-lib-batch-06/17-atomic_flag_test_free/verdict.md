# 17-atomic_flag_test_free — std::atomic_flag_test

**判定：支持**

- **feature**：atomic_flag_test · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag_test
- **规范**：cppreference `cpp/atomic/atomic_flag_test.html`；ISO 草案 [atomics.syn]（两个重载：`const volatile atomic_flag*` 与 `const atomic_flag*`）。
- **为什么引入**：自由函数形式的原子读原子标志值（非 explicit 版 = seq_cst）。
- **用例**：`case.cpp` — 初始 test=0；test_and_set 后 test=1；const 指针 `const std::atomic_flag*` 重载 test=1；clear 后 test=0。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 1b919cf3483bda12315b749c27b09be1：`a=0 b=1 c=1 d=0|`
- **FTM**：`__cpp_lib_atomic_flag_test` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

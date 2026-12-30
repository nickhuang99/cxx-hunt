# 07-atomic_flag_notify_one — std::atomic_flag_notify_one

**判定：支持**

- **feature**：atomic_flag_notify_one · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag_notify_one
- **规范**：cppreference `cpp/atomic/atomic_flag_notify_one.html`；ISO 草案 [atomics.syn]（`void atomic_flag_notify_one(atomic_flag*) noexcept`）。
- **为什么引入**：唤醒阻塞在 atomic_flag_wait 上的至少一个线程。
- **用例**：`case.cpp` — 两线程 atomic_flag_wait(&f,true)；clear 后 `std::atomic_flag_notify_one(&f)`；等 80ms 检查 woken>=1，再 notify_all，join 后 woken==2。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 4b1da8d6793d66c0d62fb260807d2ccf：`after_one_ge1=1 after_all=2|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

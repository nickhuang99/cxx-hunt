# 08-atomic_flag_notify_all — std::atomic_flag_notify_all

**判定：支持**

- **feature**：atomic_flag_notify_all · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag_notify_all
- **规范**：cppreference `cpp/atomic/atomic_flag_notify_all.html`；ISO 草案 [atomics.syn]。
- **为什么引入**：唤醒所有阻塞在 atomic_flag_wait 上的线程。
- **用例**：`case.cpp` — 两线程 atomic_flag_wait(&f,true)；clear + `std::atomic_flag_notify_all(&f)`；join 后 woken==2。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 c5425f9245e680fad1b8e180dc461017：`woke=2|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

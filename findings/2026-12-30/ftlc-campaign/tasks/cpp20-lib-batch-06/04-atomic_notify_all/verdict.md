# 04-atomic_notify_all — std::atomic_notify_all (FTM)*

**判定：支持**

- **feature**：atomic_notify_all · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_notify_all
- **规范**：cppreference `cpp/atomic/atomic_notify_all.html`；ISO 草案 [atomics.syn]。
- **为什么引入**：唤醒所有在 atomic_wait 上阻塞的线程；无等待者时无操作。
- **用例**：`case.cpp` — 两线程 a.wait(0)；store(1)+`std::atomic_notify_all(&a)`；join 后 woken==2；无等待者时再次 notify_all 无操作。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 f3eeeaa6a5336e091baae2fb1e9afe51：`woke=2|noop_ok=1|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

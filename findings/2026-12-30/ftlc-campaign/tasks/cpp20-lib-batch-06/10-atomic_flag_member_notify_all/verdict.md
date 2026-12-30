# 10-atomic_flag_member_notify_all — atomic_flag::notify_all

**判定：支持**

- **feature**：atomic_flag::notify_all · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag/notify_all
- **规范**：cppreference `cpp/atomic/atomic_flag/notify_all.html`；ISO 草案 [atomics.flag]。
- **为什么引入**：成员函数形式的 notify_all，唤醒全部等待线程。
- **用例**：`case.cpp` — 两线程 f.wait(true)；clear + `f.notify_all()`；woken==2；无等待者时 notify 无操作。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 f3eeeaa6a5336e091baae2fb1e9afe51：`woke=2|noop_ok=1|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

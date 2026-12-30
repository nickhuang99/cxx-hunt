# 06-atomic_flag_wait_explicit — std::atomic_flag_wait / std::atomic_flag_wait_explicit

**判定：支持**

- **feature**：atomic_flag_wait / atomic_flag_wait_explicit · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag_wait
- **规范**：cppreference `cpp/atomic/atomic_flag_wait.html`；ISO 草案 [atomics.syn]、[atomics.flag]（`void atomic_flag_wait_explicit(const volatile atomic_flag*, bool, memory_order) noexcept`）。
- **为什么引入**：在 atomic_flag 上阻塞等待直到标志改变或收到 notify，替代忙等。
- **用例**：`case.cpp` — flag 置位；线程 80ms 后 clear + atomic_flag_notify_one；主线程 `std::atomic_flag_wait_explicit(&f, true, memory_order_acquire)` 阻塞 ≥50ms 后返回 test==0；再以 old=true 等待立即返回（值已≠old）。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 24773f5be25979f0212c9eba08f14cfc：`blocked=1 val=0|imm=1|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

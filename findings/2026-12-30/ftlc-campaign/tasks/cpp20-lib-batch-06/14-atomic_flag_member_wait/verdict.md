# 14-atomic_flag_member_wait — atomic_flag::wait

**判定：支持**

- **feature**：atomic_flag::wait · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag/wait
- **规范**：cppreference `cpp/atomic/atomic_flag/wait.html`；ISO 草案 [atomics.flag]（`void wait(bool, memory_order = memory_order::seq_cst) const noexcept;`）。
- **为什么引入**：成员形式在 atomic_flag 上阻塞等待，直到标志值改变或收到 notify。
- **用例**：`case.cpp` — flag 置位；线程 80ms 后 clear + f.notify_one；主线程 `f.wait(true, memory_order_acquire)` 阻塞 ≥50ms 后 test=0；再以 old=true 等待立即返回。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 0776f088cb28ce25b7d7039676dc922c：`blocked=1 test=0|imm=1|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

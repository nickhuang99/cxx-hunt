# 20-atomic_member_wait — atomic<T>::wait

**判定：支持**

- **feature**：atomic::wait · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic/wait
- **规范**：cppreference `cpp/atomic/atomic/wait.html`；ISO 草案 [atomics.types.operations]（`void wait(T old, memory_order order = seq_cst) const noexcept;` + const volatile 重载）。
- **为什么引入**：成员形式阻塞等待直到值改变或被 notify，替代忙等；返回条件基于值表示比较。
- **用例**：`case.cpp` — 线程 80ms 后 store(7)+notify_one；主线程 `a.wait(0, memory_order_acquire)` 阻塞 ≥50ms，返回 val=7；再 `a.wait(3)` 值≠old 立即返回；const 引用上 const 重载 `ca.wait(3, memory_order_relaxed)` 可编译并返回。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 8c0e8fcbd91632e81c6a8551bb6d8686：`blocked=1 val=7|imm=1|const_ok=1|`
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

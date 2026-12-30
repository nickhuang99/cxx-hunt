# 02-atomic_wait — std::atomic_wait / std::atomic_wait_explicit (FTM)*

**判定：支持**（正例三方一致；volatile 指针重载探针 ftlc 接受 vs gcc/clang 拒）

- **feature**：atomic_wait / atomic_wait_explicit · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_wait
- **规范**：cppreference `cpp/atomic/atomic_wait.html`；ISO 草案 `atomics.syn.html` [atomics.syn]（`template<class T> void atomic_wait(const volatile atomic<T>*, value_type) noexcept`）。
- **为什么引入**：提供 futex 级的阻塞等待/唤醒原语，替代忙等；返回条件：值改变或被 notify。
- **用例**：`case.cpp` — 线程睡 80ms 后 store(1)+atomic_notify_one；主线程 `std::atomic_wait(&a, 0)` 阻塞（≥50ms）后返回 val=1；`std::atomic_wait_explicit(&b, 3, memory_order_relaxed)` 值≠old 立即返回。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 1f4a14f1df79c5abb928034040554fec：`blocked=1 val=1|explicit_imm=1|`
- **探针**：
  - `probe_neg_wait_3args.cpp`：`atomic_wait(&b, 7, order)` 三参调用 → 三方 cc=1 同拒（标准只提供两参 atomic_wait + 三参 atomic_wait_explicit）。
  - `probe_volatile_overload.cpp`：`volatile std::atomic<int>*` 指针调用 `atomic_wait(va, 0)` / `atomic_notify_one(va)` / `atomic_notify_all(va)` → ftlc cc=0 接受，gcc 16.2.0 / clang 23.1.7 cc=1 拒绝（libstdc++ 16.2.0 头未提供 volatile 重载，注释 "TODO add const volatile overload"）。**这是 libstdc++ 实现缺口而非 ftlc bug**（标准 [atomics.syn] 要求 volatile 重载存在，ftlc 接受了合法的标准签名）；不报 DIFF，仅记 note。
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）

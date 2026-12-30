# 01-n3659-shared_timed_mutex — 支持

**feature**：std::shared_timed_mutex · **paper**：N3659
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_timed_mutex.html`；N3659 在 C++14 引入 `std::shared_timed_mutex`（带读者共享锁 + 定时获取的互斥量，与 C++17 `shared_mutex` 同接口）。
- **用例**：`case.cpp`：`shared_lock`/`unique_lock` 读写锁、线程内二次共享锁成功、`defer_lock` + `try_lock`、`try_lock_shared_for`/`try_lock_until`/`shared_lock(m, ms)` 定时获取，输出 `counter=111 s1=1 rs=1 ws=1 ts=1`。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `ad3e7dfaeceac9e13dda2a8dbf97f3ac` 三方一致 → **支持**。
- **探针**：`s3`（拷贝构造 shared_timed_mutex）三方 cc=1 都拒；`r1`（持共享锁时 try_lock/try_lock_shared/try_lock_shared_until）clang=ftlc 输出一致，gcc 运行 rc=134（libstdc++ 断言 `__ret == 0` 中止，gcc-only 行为，gcc≠clang，不算 ftlc 差异）。
- **备注**：`__cpp_lib_shared_timed_mutex` 在 ftlc 未定义（实测 `-dM -E` 无该宏；gcc/clang 为 201402L）→ issue **#701** 已列此宏（43 个未定义之一），不重复报。见 11-n3891 目录。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

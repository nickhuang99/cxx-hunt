# 18-timedlockable — 支持

**feature**：TimedLockable named requirement · **std**：C++14（[thread.req.timing]）· **page**：named req/TimedLockable
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TimedLockable.html`；TimedLockable 要求 lock/try_lock/unlock + try_lock_for/try_lock_until，泛型代码可带超时加锁（timed_mutex/shared_timed_mutex 满足）。
- **用例**：`case.cpp`：自写 TL（委托 std::timed_mutex）经 unique_lock defer_lock 的 try_lock_for/until；std::timed_mutex 直接 try_lock_for/until；SFINAE 检测。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `862a6d7691dec83c1569e258bcc799a1` 三方一致 → **支持**。
- **探针**：`neg_mutex_no_timed.cpp`（std::mutex 调 try_lock_for）三方 cc=1 都拒。
- **备注**：FTM 无宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

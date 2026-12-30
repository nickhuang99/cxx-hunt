# 02-sharedtimedlockable — 支持

**feature**：SharedTimedLockable named requirement · **std**：C++14（[thread.req.timing]）· **page**：named req/SharedTimedLockable
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SharedTimedLockable.html`；在 SharedLockable 上增加 try_lock_for/try_lock_until/try_lock_shared_for/try_lock_shared_until，使读写锁可以带超时获取（超时返回 false，不抛异常）。
- **用例**：`case.cpp`：shared_timed_mutex 四个 timed 操作；负超时 try_lock_for(-1ms) 必须立即失败不挂死；持共享锁时 try_lock_shared_for 成功、另一线程 try_lock_for 失败；SFINAE 检测 4 个 timed 操作。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `7326966b8ec59a3db70c6fe246cc31bb` 三方一致 → **支持**。
- **探针**：`neg_mutex_no_timed.cpp`（std::mutex 调 try_lock_for）三方 cc=1 都拒。
- **备注**：FTM 无对应宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

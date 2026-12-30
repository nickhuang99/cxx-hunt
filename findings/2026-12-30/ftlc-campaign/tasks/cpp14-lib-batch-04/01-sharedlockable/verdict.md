# 01-sharedlockable — 支持

**feature**：SharedLockable named requirement · **std**：C++14（[thread.req.lockable.req]）· **page**：named req/SharedLockable
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SharedLockable.html`；SharedLockable 是 C++14 引入的 named requirement：lock/try_lock/unlock + lock_shared/try_lock_shared/unlock_shared。它抽象出「读写锁」概念，community 可据此编写同时支持独占与共享所有权的泛型锁（shared_lock、std::lock 等）。
- **用例**：`case.cpp`：最小满足 SharedLockable 的 MyShared（委托 shared_timed_mutex）；shared_lock 双重共享锁 + 线程内共享锁；unique_lock 独占锁；try_to_lock 共享锁；std::lock 双锁 defer_lock；SFINAE 检测 6 个操作齐全。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `55f88bd8087954046bd8a6f08ed58afc` 三方一致 → **支持**。
- **探针**：`neg_only_excl.cpp`（只有 lock/try_lock/unlock 的类型用 shared_lock）三方 cc=1 都拒（缺 lock_shared/unlock_shared）。
- **备注**：FTM 无对应宏。`docs/differences.md:87` 的 rbegin 类型差异与本条无关（见 11）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

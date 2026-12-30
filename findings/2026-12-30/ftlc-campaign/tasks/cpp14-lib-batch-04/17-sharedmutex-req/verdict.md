# 17-sharedmutex-req — 支持

**feature**：SharedMutex named requirement · **std**：C++17（C++14  precursors：SharedTimedMutex/SharedLockable）· **page**：named req/SharedMutex
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SharedMutex.html`；SharedMutex 是 C++17 的 named requirement（lock/try_lock/unlock + lock_shared/try_lock_shared/unlock_shared 六件套），与 SharedTimedMutex 的关系是「去掉 timed」。C++14 清单收录用于对照。
- **用例**：`case.cpp`：最小满足 SharedMutex 的 SM（委托 shared_timed_mutex）用 unique_lock/shared_lock 加锁；try_lock/try_lock_shared；SFINAE 六操作检测（SM 与 std::shared_timed_mutex 均为 1）。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `fe23334c927f4f5388a769f8fa76163f` 三方一致 → **支持**。
- **探针**：`neg_not_shared_mutex.cpp`（Lockable-only 类型调 lock_shared）三方 cc=1 都拒。
- **备注**：FTM 无宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

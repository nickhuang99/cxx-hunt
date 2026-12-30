# 03-sharedtimedmutex-req — 支持

**feature**：SharedTimedMutex named requirement · **std**：C++14（[thread.req.lockable.timed]）· **page**：named req/SharedTimedMutex
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SharedTimedMutex.html`；SharedTimedMutex = SharedTimedLockable + TimedLockable，是 std::shared_timed_mutex 必须满足的完整操作集。
- **用例**：`case.cpp`：用 SFINAE 检查 lock/unlock/try_lock + lock_shared/unlock_shared/try_lock_shared + 4 个 timed 操作都存在于 std::shared_timed_mutex；返回类型均为 bool；实际加解锁。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `cc8100435e6bd081b2db4894d526932d` 三方一致 → **支持**。
- **探针**：`neg_shared_only_no_timed.cpp`（SharedMutex-only 类型调 try_lock_shared_until）三方 cc=1 都拒。
- **备注**：FTM `__cpp_lib_shared_timed_mutex` 在 ftlc 未定义（gcc/clang 201402L）= known #701，不新报。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

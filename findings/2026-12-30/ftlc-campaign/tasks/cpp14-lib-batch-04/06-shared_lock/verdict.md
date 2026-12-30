# 06-shared_lock — 支持

**feature**：std::shared_lock · **paper**：N3659 · **std**：C++14（[thread.lock.shared]）· **page**：thread/shared lock
- **规范/为什么引入**：cppreference `/mnt/cpp/thread/shared_lock.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_lock.html`）；shared_lock 是共享所有权的锁包装（对应 unique_lock），构造时 lock_shared，析构 unlock_shared，支持 defer_lock/try_to_lock/adopt_lock 与 timed 构造。
- **用例**：`case.cpp`：构造即锁、move 构造转移所有权、defer_lock + try_lock、adopt_lock、swap、mutex()、release()、timed 构造（chrono）。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `678ad8808a80de4f112c140979fe47e0` 三方一致 → **支持**。
- **探针**：`neg_copy_ctor.cpp`（shared_lock 拷贝构造）三方 cc=1 都拒（move-only）。
- **备注**：FTM 无宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

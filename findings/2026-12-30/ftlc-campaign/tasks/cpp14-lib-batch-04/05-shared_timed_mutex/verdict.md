# 05-shared_timed_mutex — 支持

**feature**：std::shared_timed_mutex · **paper**：N3891 · **std**：C++14（[thread.sharedtimedmutex.class]）· **page**：thread/shared timed mutex
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_timed_mutex.html`；N3891 重新引入带共享/独占且可定时获取的互斥量（C++11 曾去掉）。shared_lock 提供共享所有权，unique_lock 提供独占。
- **用例**：`case.cpp`：shared_lock 读锁 + 线程内二次共享锁；unique_lock 写锁；try_lock_for/until、try_lock_shared_for/until、try_lock、try_lock_shared。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `7c503e47c18baa0219ccfedf8ff9c39d` 三方一致 → **支持**。
- **探针**：`neg_move_ctor.cpp`（shared_timed_mutex 移动构造）三方 cc=1 都拒（拷贝/移动均删除）。
- **备注**：FTM `__cpp_lib_shared_timed_mutex` 在 ftlc 未定义 = known #701，不新报（见 03）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

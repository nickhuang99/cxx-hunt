# 07-atomic-shared_ptr — atomic_xxx(shared_ptr) + std::atomic<std::shared_ptr<T>> — `-std=c++20 -O0`

**判定：支持**

- **feature**：atomic_xxx(shared_ptr) + std::atomic<std::shared_ptr<T>>（C++20 行）
- **page**：cppreference `cpp/memory/shared_ptr/atomic`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/atomic.html）；规范/提案：C++20 deprecates free atomic_xxx (removed C++26), P0718R2 adds atomic<shared_ptr>
- **为什么引入**：C++20 引入 atomic<shared_ptr<T>> 偏特化；自由函数 atomic_xxx(shared_ptr*) 在 C++20 deprecated（LWG ？，removed C++26）。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 07-atomic-shared_ptr-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=44b05de994d01c09d3a0bd8be7fd83f0 out=st=2|ex=2,3|cas=1,4|cas_fail=0,4|lf=0|atom=10|aex=10,11|same=1|conc=0|~
   gcc   run_rc=0 md5=44b05de994d01c09d3a0bd8be7fd83f0 out=st=2|ex=2,3|cas=1,4|cas_fail=0,4|lf=0|atom=10|aex=10,11|same=1|conc=0|~
   clang run_rc=0 md5=44b05de994d01c09d3a0bd8be7fd83f0 out=st=2|ex=2,3|cas=1,4|cas_fail=0,4|lf=0|atom=10|aex=10,11|same=1|conc=0|~
```
- **依据/备注**：case.cpp 测 atomic_store/load/exchange/compare_exchange/is_lock_free + atomic<shared_ptr> load/exchange/多线程并发读；三方一致（gcc/clang -Wall 有 deprecated 警告，ftlc 无警告，非差异；警告不判 DIFF）。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0

<!-- doc-class: normative -->
# 心得 · 操作员的问题：lock-free 只是"效率差别"吗？（2026-12-24）

操作员的总结（大致对，但有两处要点要修正）：
> 由委员会交给实现者（编译器）决定 → 只是效率差别；atomic type 本身都支持，只是 lock-free 与否；
> GCC 和 clang 用不同成本实现；atomic int 或 3 字节 struct 能 atomic，但不一定 lock-free。

## 一、对的部分
1. **是否 lock-free 由实现定义**：[atomics.lockfree]/1 只说宏值 0/1/2 unspecified；[atomics.types.operations]/4
   `atomic<T>::is_always_lock_free = implementation-defined`。实现 = 编译器 + 目标架构 + 运行时库（libatomic）。
2. **任何 trivially copyable 类型都能做 atomic**：[atomics.types.generic.general]/1 只要求 trivially copyable /
   copy/move constructible/assignable，与"硬件有没有对应指令"无关。3 字节 struct 完全能是 `std::atomic<Three>`、
   也能被 `std::atomic_ref<Three>` 引用（[atomics.ref.generic.general]/2 同样只要求 trivially copyable）。
3. **GCC 与 clang 可以不同**：同一台 x86-64 机器上，16 字节类型 GCC（含 -mcx16）说 `is_always_lock_free=false`、
   走 libatomic 调用；clang 在 -mcx16 下说 true、直接出 cmpxchg16b。两边都合法（implementation-defined）。

## 二、要修正的第一点：lock-free 不是"效率"，是**进度保证**（forward progress）
- [intro.progress]/2：lock-free 的原子操作属于 "lock-free executions"：(2.1) 若只有这一个线程未阻塞，它**必须完成**；
  (2.2) 多个并发 lock-free 执行时，至少一个应完成。即"不会因为别人被换出而卡死"。
- [atomics.lockfree]/4 **原文**："Atomic operations that are not lock-free are considered to potentially block"。
  非 lock-free 的 atomic 操作，标准允许它阻塞（比如抢互斥锁）。
- 这条差别有**硬性后果**，不是性能问题：
  · [support.signal]/2-3：信号处理函数里只有"plain lock-free atomic operations"是 signal-safe；非 lock-free 的
    atomic 调用不能放进信号处理函数（否则 UB）。
  · [atomics.types.operations]/6：`atomic<T>::store/load` 等的 `volatile` 重载要求 `is_always_lock_free` 为 true。
  · [atomics.ref.generic.general]/5：`is_always_lock_free==false` 且 T 是 volatile → 程序 ill-formed。
  · [atomics.ref.ops]/5：atomic_ref 构造要求对象对齐到 required_alignment（对齐不够 = UB）。
- 所以标准用词是"yes/no 的保证"，不是"快/慢"。当然 lock-free 通常也更快（实测见第三节）。

## 三、要修正的第二点：实现"不同成本"不等于"不同种类"，具体怎么实现有实物可看
- **非 lock-free 的 atomic = 库里的锁**：GCC 的 libatomic 源码（/mnt/sda1/gccdev/gccs/gcc-15.3.0/libatomic/）：
  · config/posix/lock.c：`static struct lock locks[NLOCKS]`（NLOCKS = 4096/64 = 64），每个是一个
    `pthread_mutex_t` 加 64 字节填充；`addr_hash(ptr) = (uintptr_t)ptr/64 % 64` → **按地址哈希的锁池**。
  · gload.c:93 / gstore.c:101 / gcas.c:110 / gexch.c:131：`libat_lock_n(mptr, n)` 就是 pthread_mutex_lock。
  · 实测：`std::atomic<Three> x; x.load(); x.store(...)` 编译为 `call __atomic_load` / `call __atomic_store`
    （libatomic，链接了 libatomic.so.1），`is_lock_free()` 返回 0。
- **lock-free 的 atomic = 一条 CPU 指令**（x86-64 上 1/2/4/8 字节为 mov/lock cmpxchg/xchg 等，无需库调用）。
- **16 字节在 GCC**：gcc/config/x86 要求 "can_compare_and_swap_p && can_atomic_load_p" 同时成立才算
  always lock-free（gcc/builtins.cc:7245 fold_builtin_atomic_always_lock_free）。16 字节在 x86-64 上 load 只能靠
  cmpxchg16b 模拟（libatomic 里 FAST_ATOMIC_LDST_16 定义为 0，注释："Since load and store are implemented with CAS,
  they are not fast"），故 GCC 一律判 false；clang 判 true。两边都符合标准（implementation-defined）。
- 顺带：libat_is_lock_free()（glfree.c）只在"该大小/对齐下硬件真的都有 lock-free 指令"时返回 true，
  注释还说明 "Users likely expect lock-free to also mean fast, which is why we do not return true if, for example,
  we implement loads with this size/alignment using a CAS"。

## 四、实验（回答"你有做过实验吗"）
1) 38 类型 × 5 编译器（见 09 报告，md5 4d111562…）：26 个 always lock-free，12 个 false（3/5/6/7/12/24/32 字节
   struct、long double、__int128、packed、alignas16/32）。
2) **成本实测**（evidence/atomic_three_cost_bench.cpp，GCC 16.2 -O2 -pthread，每线程 300000 次 load+store）：
   | 线程数 | atomic<int> | atomic<long long> | atomic<Three>(3 字节) | Three / long long |
   |---|---|---|---|---|
   | 1 | 0.007 s | 0.006 s | 0.027 s | **4.4x** |
   | 4 | 0.044 s | 0.047 s | 0.206 s | **4.4x** |
   → 3 字节 struct 的 atomic 能用、结果正确（4 线程并发跑完后 is_lock_free=0、值一致），但代价约 4.4 倍：
   这就是"锁 vs 指令"的实际成本差别，也是操作员说的"成本不同"的实测数字。
3) 对齐：required_alignment 可大于 alignof（S16: alignof 8 → required_alignment 16）。

## 五、一句话回答
"atomic type 本身都能支持；是不是 lock-free 由实现（编译器+目标架构）定。" —— 对。
"只是效率差别" —— 不准确：lock-free 是标准里的**进度保证**（[intro.progress]/2），非 lock-free 的标准允许它阻塞
（[atomics.lockfree]/4），并直接影响 signal-safe、volatile 重载、atomic_ref 的对齐前置条件。
"GCC 和 clang 不同成本" —— 准确说是**不同的实现选择**：都用 libatomic 的锁池实现非 lock-free 类型（GCC 的锁池
是 64 个按地址哈希的 pthread_mutex_t），而"某类型算不算 always lock-free"由各自编译器按自己的指令能力判断
（16 字节：GCC 永远 false，clang -mcx16 下 true）。实测成本差 ~4.4x。

<!-- doc-class: normative -->
# 澄清 · "4.4 倍" 不是 GCC 比 clang 慢（2026-12-24）

操作员问：到底谁快？GCC 还是 clang？差了 4.4 倍是不是说 GCC 慢 4.4 倍？

## 一句话
**不是。** 4.4 倍是「同一种编译器内：lock-free 的 `long long` 对 非 lock-free 的 3 字节
`std::atomic<Three>`」的比值（锁池 vs 一条指令），**不是** GCC 与 clang 之间的对比。
按实际测量，同一类型上 GCC 与 clang **差不多一样快**（差值在噪声内）。

## 为什么会有这个误解
我上一封写「GCC 用 libatomic 锁池」「GCC 对 16 字节判 false、clang 判 true」，并把 4.4 倍
放在同一段之后，读起来像"GCC 慢 4.4 倍"。准确的说法分两层：

1. **同一个类型在两编译器之间**：见下表，GCC 16.2 与 clang 17.0.6 都调用**同一个 libstdc++/libatomic**
   （本机两者都链 /mnt/sda1/gccdev/install/lib64/libatomic.so.1），所以对同一类型的实现与速度相同。
   实测（4 线程 × 300000 次 load+store，-O2 -pthread）：
   | 类型 | GCC 16.2 | clang 17.0.6 |
   |---|---|---|
   | atomic<long long>（lock-free，一条指令） | 0.046 s | 0.040 s |
   | atomic<Three>（3 字节，走 libatomic 锁池） | 0.216 s | 0.198 s |
   | 比值（非 lock-free / lock-free） | **4.7x** | **5.0x** |
   （1 线程档：GCC 4.4x、clang 4.3x）→ 两个编译器的倍数几乎一样。
2. **GCC 与 clang 真正不同的地方只有"判定"**：对 16 字节 struct，
   GCC 说 `is_always_lock_free=false`，clang 在 `-mcx16` 下说 `true`。
   但实测两者 16 字节 load+store 的耗时**也几乎一样**（4 线程 0.096~0.100 s，都是 2.1~2.4x
   于 long long）：clang -mcx16 虽然判 true，生成的也是 cmpxchg16b（一个较慢的 CAS 循环），
   没有比 GCC 走的 libatomic 路径更快。即"判定不同 ≠ 速度不同"。

## 16 字节对照实测（4 线程 × 300000 次 load+store，GCC/clang 都编）
| 构建 | long long | S16(16B) | 比值 | is_lock_free(S16) | is_always_lock_free |
|---|---|---|---|---|---|
| GCC 16.2 默认 | 0.046 s | 0.096 s | 2.1x | 0 | 0 |
| GCC 16.2 -mcx16 | 0.044 s | 0.097 s | 2.2x | 0 | 0 |
| clang 17 默认 | 0.042 s | 0.100 s | 2.4x | 0 | 0 |
| clang 17 -mcx16 | 0.042 s | 0.096 s | 2.3x | 0 | **1** |

## 谁快谁慢（回答"到底谁快"）
- lock-free 类型（int、long long、double、指针、1/2/4/8 字节 struct）：一条 CPU 指令，最快。
- 非 lock-free 类型（3 字节 struct、12 字节 struct、16 字节、long double）：走原子库的锁（libatomic
  的 64 把地址哈希 pthread_mutex），比 lock-free 慢约 4.4–5 倍。
- GCC 与 clang 之间：同一类型速度基本相同（它们共享同一个 libatomic 运行库）；差异主要是
  `is_always_lock_free` 的判定口径（16 字节），不是性能。
- 数据文件：evidence/atomic_three_cost_gcc_vs_clang.txt、evidence/atomic_s16_cost_gcc_vs_clang.txt。

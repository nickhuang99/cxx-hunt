# Memory order 反例实验 —— 128 位大整数的撕裂（memory_order-bigint-experiments）

**日期** 2026-12-28 ｜ **编译器** g++ (GCC) 16.2.0 本地构建 `/mnt/sda1/gccdev/install/bin/g++`
**命令** 每个 e*.cpp：`g++ -std=c++20 -O1|-O2 -pthread eN.cpp -o eN [-latomic]`，运行时 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
**原始输出** `outputs.txt`（本目录，逐字粘贴自本机运行）

## 一句话结论表

| # | 实验 | 实测结果（本机） | 它防止了什么 |
|---|---|---|---|
| e1 | `is_lock_free` 家族 | `atomic<uint64_t>::is_always_lock_free=true`；`atomic<Big>`(16B)/`atomic<__int128>`=**false** | 以为 std::atomic 对任意大小都无锁 —— 语言允许写 `atomic<Big>`，但它退化成内部锁 |
| e2 | 非原子 Big（两个 64 位读） | -O0: torn 52,692/20,000,000；-O2: torn=0（编译器用 **一条 16 字节 `movdqa` 读**，见下） | 以为「分两次读天然安全」；同时暴露「-O2 把两次 64 位读合成一条向量读」这种**优化把撕裂藏起来**的陷阱 |
| e3 | **两个各自 atomic\<uint64_t\> 拼 Big** | torn **3,236,427/5,000,000 = 64.7%** | **最关键**：原子性是「单个对象」的 —— 拆成两个 atomic 成员得不到大对象的原子性 |
| e4 | 一整个 `std::atomic<Big>` | `is_lock_free()=0`；torn=0/2,000,000（需要 `-latomic`，动态链接 libatomic.so.1） | 以为 std::atomic\<Big\> 是真无锁 —— 它只是「加锁实现」，别在信号处理里用 |
| e5/e6/e12 | relaxed 无 happens-before | x86 上 **0/200000** | 不是「x86 上就等于有 HB」，而是 x86 TSO 下 store 自带 release 语义 —— 这是平台巧合，不是可移植的保证 |
| e7 | seqlock 正确 vs 忘了 seq 检查 | 有 seq 检查 torn=0；**忘了检查 torn=2,026/2,000,000** | 把「检查 seq」当成可选步骤 |
| e8 | `atomic_ref<Big>` | `is_lock_free()=0`、`is_always_lock_free=0`，能 store/load（要 `-latomic`） | 以为 atomic_ref 只支持 ≤8 字节 |
| e9 | `atomic_ref<__int128>` | `is_lock_free()=0`，能 store/load，反汇编出现 `__atomic_load_16`/`__atomic_store_16` call | 以为 128 位 atomic_ref 会被拒编 —— 实际是**能编能跑但用锁** |
| e10 | store buffering (Dekker) | x86: relaxed 与 seq_cst 都是 0/200000（x86 不会出现两个 load 都读 0） | 这一条 x86 上测不出差别，不能说「relaxed 足够」 —— 只是 x86 的 TSO 救了你 |
| e11 | `atomic_ref<不 trivially copyable>` | 编译错：`atomic_base.h:1679: static_assert(is_trivially_copyable_v<value_type>);` | 以为 atomic_ref 能作用在 string/vector 上 |
| e13 | volatile Big 也挡不住 | 编译错/数据竞争 | volatile 不是原子，也不是同步 |

## 关键的「它防止了什么」

1. **「两个 atomic 成员拼起来就是大对象的原子」** —— e3 实测 64.7% 撕裂。原子性只保证**单个对象**；把 16 字节拆成两个 `atomic<uint64_t>`，两次 load 之间 writer 可以改掉另一半。
2. **「std::atomic\<Big\> 就是 lock-free」** —— e1/e4：`is_always_lock_free=false`、`is_lock_free()=0`，实际走 libatomic 的 `__atomic_load_16`/`__atomic_store_16`（链接时 `ldd` 可见 libatomic.so.1，不带 -latomic 报 undefined reference）。锁实现不能用在不许阻塞的场合（信号处理、实时）。
3. **「-O2 跑出来 0 撕裂所以没事」** —— e2 在 -O0 撕裂 52,692 次，-O2 却是 0：编译器把两次 64 位读合成了**一条 16 字节 vector 读**（实测 -S 输出 `movdqa %xmm0`/`movdqu`）。优化把**数据竞争变成了「看起来原子」**，但这是 UB 下编译器碰巧给的假象，换个优化级别/编译器/月份就没了。
4. **「relaxed 和 seq_cst 在 x86 上跑的一样」** —— e5/e6/e10/e12 全部 0，因为 x86 TSO 下 store≈release、load≈acquire、且 store buffer 不会让两个 load 都读 0。**不是标准说它们等价**，是架构巧合；换 ARM64 就会看到。
5. **「atomic_ref 能作用在任何类型上」** —— e11 编译期 static_assert `is_trivially_copyable_v<value_type>` 拒绝 `std::string` 成员的结构体（[atomics.ref.generic]/1: T must be trivially copyable）。
6. **「128 位 atomic_ref 不能编译」** —— 实测能编能跑，但 `is_lock_free()=0`；所以「能不能用」和「是不是 lock-free」是两个问题。

## 文件

- `e1_lockfree.cpp` … `e13_nonatomic_volatile.cpp`（e13 是失败的诱饵，编译报错，保留说明 volatile 不是解）
- `outputs.txt` 全部 51 行原样输出
- 复现：`cd <本目录> && for f in e*.cpp; do g++ -std=c++20 -O1 -pthread $f -o /tmp/x -latomic && LD_LIBRARY_PATH=... /tmp/x; done`

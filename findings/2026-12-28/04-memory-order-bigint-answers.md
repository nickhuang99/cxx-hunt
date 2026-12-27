# Memory order 反例实验 —— 6 问自答（HP 本机 g++ 16.2.0，全部数字来自本目录 outputs.txt）

实测命令：`/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O1|-O2 -pthread eN.cpp -o /tmp/eN [-latomic]`，
运行 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /tmp/eN`。原始输出在 `outputs.txt`（51 行）。

## Q1 is_always_lock_free 是几？为什么语言允许写但库不保证 lock-free？

`e1_lockfree.cpp` 实测：
```
sizeof(uint64_t)=8 alignof=8
sizeof(Big)=16 alignof(Big)=8
sizeof(__int128)=16 alignof=16
atomic<uint64_t>::is_always_lock_free = true
atomic<Big>     ::is_always_lock_free = false
atomic<__int128>::is_always_lock_free = false
atomic<Big>().is_lock_free()     = false
atomic<__int128>().is_lock_free()= false
atomic<uint64_t>().is_lock_free()= true
```
语言（[atomics.types.generic]）只要求 `atomic<T>` 对 **任意 trivially copyable T** 都能实例化；它把「是否无锁」定成运行时查询
（`is_lock_free()`）和一个编译期提示（`is_always_lock_free`），**不要求实现必须无锁**。库的做法是：≤ 8 字节走 `lock xadd/cmpxchg` 一条指令，
16 字节 x86-64 默认没有单条通用的「读-改-写」路径，于是落到 libatomic 的 `__atomic_load_16`/`__atomic_store_16`（内部可能是 `lock cmpxchg16b` 循环或一张带锁的表）。
所以「能写」和「锁-free」是两件事：写 `std::atomic<Big>` 编译通过，但查询告诉我们它**不是** lock-free（见 Q4）。

## Q2 非原子 128 位分两次 64 位读的撕裂率？

`e2_nonatomic_torn.cpp`（写线程交替写 {1,2}/{3,4}，读线程拆成两个 64 位读）：
- `-O0`：**torn=52,692 / 20,000,000 ≈ 0.26%**（实测数字每次会变，同一台机器重复跑量级相同）
- `-O2`：**torn=0 / 20,000,000** —— 这是一个必须解释的假象：`g++ -O2 -S` 的输出里，编译器把两次 64 位读/写
  **合成了一次 16 字节的 SSE 读/写**（`movdqa .LC0(%rip),%xmm0` / `movups %xmm0,(%rax)`）。
  也就是说 `-O2` 是在 UB 上碰巧给了「向量化单次访问」，这个「原子性」是编译器送的，不是语言保证的；
  换优化级别、换编译器、换月份它就会消失（见 -O0 的 52,692）。
**它防止了什么**：防止「优化级别不同就以为数据竞争消失了」——数据竞争在 -O2 里被优化藏起来了，不是被修好了。

## Q3 两个 `std::atomic<uint64_t>` 拼起来的撕裂率？为什么「单个对象原子」这里失效？

`e3_two_atomics_torn.cpp`：**torn=3,236,427 / 5,000,000 (64.7%)**。这是全部数字里最高的一条，原因正是题目的关键：
**原子性只属于「单个对象」**。`lo.store(...)` 原子、`hi.store(...)` 原子，但两次 store 之间 writer 可以操作另一个对象，
两次 load 之间同样会被插进另一半的写：读者可能看到 lo=1（上一次的值）而 hi=4（这一次的值）。
标准没有「两个独立原子对象合起来仍然原子」的保证（[intro.races] 的 atomic 保证是 per-object 的）。
**它防止了什么**：防止把「成员各自 atomic」当作「整个大整数 atomic」——这是一个 64.7% 撕裂率的实锤。

## Q4 整个 `std::atomic<Big>` 的撕裂率与 is_lock_free？不加 -latomic 会缺什么符号？

`e4_atomic_big.cpp`（带 `-latomic`）：`is_lock_free() = 0`，**torn=0 / 2,000,000**。
`ldd /tmp/e4` 显示 `libatomic.so.1 => /lib/x86_64-linux-gnu/libatomic.so.1`；`objdump -T` 可见未定义符号
`__atomic_load_16` / `__atomic_store_16` / `__atomic_is_lock_free`（LIBATOMIC_1.0）。
不加 `-latomic` 的链接行为两个编译器不一样（实测）：
- **g++ 16.2.0**：不写 `-latomic` 也能链接成功（ldd 显示它仍然拉进了 libatomic.so.1，因为 libstdc++ 依赖它）；
- **clang++ 17.0.6**（本机同样链接同一份 GCC 16 的 libstdc++）：`undefined reference to '__atomic_is_lock_free'`、
  `'__atomic_load'`、`'__atomic_store'` —— 缺的正是 libatomic 的符号。
所以「不加 -latomic 会报什么」取决于编译器/驱动，但报的符号是同一族（`__atomic_*`）。
**它防止了什么**：防止以为 `std::atomic<Big>` 就是无锁——`is_lock_free()=0` 说明内部是在加锁（或走 libatomic 的锁表）。
所以它不能用在信号处理函数、实时路径；无锁实现要自己写 seqlock / RCU / hazard pointer（见 Q6）。

## Q5 memory_order 五个值各保什么、不保什么？可见性反例实测

标准五种（[atomics.order]）：relaxed / acquire / release / acq_rel / seq_cst。
- relaxed：只保**该对象**这一次访问不被撕裂（单次原子），**不**建立跨对象的 happens-before；不保证写顺序、不保证别的变量可见。
- release（store 侧）：把此前的写「发布」出去；acquire（load 侧）：与此前看到该值的 store 建立 happens-before。
- acq_rel：两者兼有（RMW 用）。
- seq_cst：再加一条**全程序单序**（所有 seq_cst 操作有一个一致的顺序）。

**我在 HP 本机实测的反例（e5/e6/e10/e12）**：relaxed 写 data=42 后写 flag=1、读方 poll flag 再读 data，
- `e5_relaxed_no_hb`：data_still_0=0 / 200000
- `e6_seqcst_vs_relaxed`：relaxed 0/200000；release/acquire 0/200000
- `e12_relaxed_visibility_spin`：0 / 200000
- `e10_store_buffering`（Dekker 两变量）：relaxed 0/200000；seq_cst 0/200000
**全部是 0** —— 必须诚实说明：x86-64 是 TSO，硬件上 store 自带 release、load 自带 acquire，且 store buffer 不会让两个
load 都读 0，所以在 x86 上 relaxed 和 seq_cst **看起来**没差别。这说明的是「x86 的架构巧合救了这份代码」，
**不能**推出「relaxed 和 seq_cst 等价」。要观察到差别得换弱内存模型（ARM64）或做 litmus 形式的 stress；这一条我没有在 HP
上看到非 0，就不编非 0 的数字。**它防止了什么**：防止「我在 x86 上跑对了」当成「我的 relaxed 是对的」——这是最常见的误判之一。

## Q6 我自己加的反例（≥2）

### (a) seqlock：正确写法 vs 忘了检查 seq（e7_seqlock.cpp）
```
seqlock with seq check torn=0   without seq check torn=2,026/2,000,000
```
写方：seq 变奇数 → 写 data → seq 变偶数（release）；读方：读 seq1（acquire）→ 读 data → 读 seq2，若 seq1==seq2 且为偶数才用。
**忘了检查 seq**（直接返回 data）就退化成 Q2 的非原子读，实测 2,026 次撕裂。**它防止了什么**：
seqlock 的「检查」不是可选的装饰，是它唯一的保证来源。

### (b) `atomic_ref` 用在非 trivially copyable 的类型上（e11）
```
bits/atomic_base.h:1679: static assertion failed
  static_assert(is_trivially_copyable_v<value_type>);
  * 'NTC' is not trivially copyable
```
`std::atomic_ref<std::string>` 类的东西**编译期就拒绝**（[atomics.ref.generic] 要求 T trivially copyable）。

### (c) `atomic_ref<Big>` / `atomic_ref<__int128>`（e8 / e9）
- `atomic_ref<Big>`（16 字节）：`is_lock_free()=0`、`is_always_lock_free=0`，但能 store/load（走 `__atomic_load_16`/`__atomic_store_16`）。
- `atomic_ref<__int128>`：同样 `is_lock_free()=0`，能编能跑，`v=7`；`-S` 反汇编里出现 `__atomic_load_16`/`__atomic_store_16` 的 call。
**它防止了什么**：防止两个方向的误判 —— ①「atomic_ref 只能用于 ≤8 字节」（不是，能作用于 16 字节但用锁）；
②「128 位 atomic_ref 会编译失败」（它编译通过，只是 `is_lock_free()==0`）。另外 `atomic_ref<uint64_t>` 实测 `is_lock_free()=1`，
和 `atomic<Big>` 形成直接对照。

### (d) volatile 不是解（e13_nonatomic_volatile.cpp）
`volatile Big` 上写 `shared = Big{1,2}` 直接编译错（`passing 'volatile Big' as 'this' argument discards qualifiers`），
并且 volatile 既不原子也不建立同步 —— **它防止了什么**：防止拿 volatile 当「轻量 atomic」用。

## 心得（我自己的理解，不是手册复述）

我一开始写 atomic 的例子是「照本宣科」：把 `fetch_max`、`is_lock_free` 这些 API 当函数手册抄一遍。
做完这些实验才明白 nick 说的「先理解 memory order 才能做 atomic 的例子」是什么意思：
**atomic 的核心不是「有一个函数叫 store」，而是「一次访问的作用域有多大」**。
`std::atomic<uint64_t>` 的原子性边界是那 8 个字节；你把它拆成两个成员，边界就变成两条互不相干的线，
中间就是撕裂（实测 64.7%）。`std::atomic<Big>` 看起来把边界扩张到 16 字节，代价是 `is_lock_free()=0`——
它用一把锁把边界「手动」合起来，于是你得到了原子性但失去了无锁的进度保证。
`memory_order` 决定的是**这条边界和其他内存操作之间的可见性/顺序**，不是「快一点或慢一点」的开关：
relaxed 在 x86 上跑得和 seq_cst 一样对，只是 TSO 的巧合，换架构就原形毕露。
所以 atomic 的例子如果只写「这是 fetch_max 的用法」，就没有回答「它防止了什么」——这一点我接受批评并已改。

## 补充（PM 复核后要求：StoreLoad 那条必须造出非 0）

### e14_dekker_storeload.cpp（第一版：per-thread 计数，配对不可靠）
它只统计「某线程读到对方 0」的次数（1997724 / 1997364），这不是 (0,0) 计数，**配对不成立**（两线程不同步）。

### e15_dekker_litmus.cpp（**正确版：epoch 屏障 + 联合统计**）
每轮 x=y=0 → A: x=1; r1=y → B: y=1; r2=x，两线程用 epoch/arrived 原子屏障同步后才进下一轮并统计 **r1==0 && r2==0**：
```
relaxed: both loads saw 0 : 27329 / 200000      （另一次 3082 / 200000，每次会变）
seq_cst: both loads saw 0 : 0 / 200000
```
**这是 x86-TSO 上唯一可观测的重排 StoreLoad**：relaxed 的 store 还在 store buffer 时 load 就发出了，于是两读都读 0；
seq_cst 把它禁掉（全局单序），实测恒 0。
为什么之前的 e10 是 0/200000：e10 用「两个线程各自 store→load 但两次 join 后统一统计」，**没有用屏障把两个线程锁在同一轮**，
且每轮新建线程开销让窗口对不上 —— 不是 x86 没这个现象，是我的实验没对齐。这一条现在**观测到了非 0**（27329/200000 ≈ 13.7%）。
**它防止了什么**：防止「x86 上 relaxed 和 seq_cst 一样」这个错误结论；也防止「我写了一个测试没测出来就写成有/无」。

### e16_atomic_ref_align_const.cpp（[atomics.ref.generic]/1 的两条约束，实测）
```
atomic_ref<int>::required_alignment     = 4      alignof(int)     = 4
atomic_ref<uint64_t>::required_alignment= 8      alignof(uint64_t)= 8
atomic_ref<__int128>::required_alignment= 16     alignof(__int128)= 16
atomic_ref<const int>.load() = 5   （atomic_ref<const T> 合法：value_type=remove_cv_t<T>）
   原子写入对它不可用（只能读，const 对象上 store 是 ill-formed）
misaligned int address % 4 = 1 → aligned ok? false
```
标准原文（本地草案 atomics.ref.ops，[atomics.ref.ops]/5）：
"constexpr atomic_ref(T& obj); **Preconditions: The referenced object is aligned to required_alignment.**"
—— 是 **Preconditions（未对齐是 UB，无诊断）**，不是约束；库不会替你检查，必须自己 `assert(addr % required_alignment == 0)`。
另外 [atomics.ref.generic] 要求 T **trivially copyable**（e11 的 static_assert 已实测）。

### 常见误解澄清（PM 要求写进笔记）
- **误解**：「atomic_ref 只能用于 ≤ 8 字节（指针宽度）的类型」→ **错**。实测 atomic_ref<Big>（16B）编译通过、能 store/load，
  只是 `is_lock_free()=0`（走 libatomic `__atomic_load_16/__atomic_store_16`）；`atomic_ref<uint64_t>` 是 `is_lock_free()=1`。
  真正被拒的是**非 trivially copyable** 的类型（编译期 static_assert）。

## 为 ex39/ex40 重写准备的实测（fetch_max 的「它防止了什么」）

`e17_atomic_max_lost_update.cpp`（g++ 16.2.0 -std=c++26，-O0/-O2，volatile 阻止编译器把循环消掉）：
- 非原子的 `int cur = maxv; if (v > cur) maxv = v;` 四线程各 200000 次：**有轮次 lost=1**（实测 final max = 400000 / 200000 / 600000，
  应为 800000）—— load-compare-store 不是原子的，两个线程读到同一个 cur 后都写，谁的值大谁留下，另一个更新丢了；
- 同规模 `atomic<int>::fetch_max(v, relaxed)`：**每次都 800000，lost=0**；`is_lock_free()=1`（int 是指针宽度内的 built-in 类型）；
- 对照 `++counter`（volatile long）：4×500000 只得到 583235 / 636324 / 595764（应为 2000000）——带 volatile 也照样丢。
**它防止了什么**：多线程对同一变量做 max 更新时，用 load-compare-store 会丢更新（实测 800000 变 400000）；
`fetch_max` 是单对象 RMW 原子操作，要么把旧值换成更大值，要么不动 —— 所以它必须是原子的，不能拆成「读—比—写」。
（**口径必须写清**：-O2 下 plain-max 三次 trial 实测全 lost=0，-O0 才出现 lost=1（400000/200000）——
原因是 -O2 编译器把 `cur = maxv; if (v>cur) maxv = v;` 的 load 在循环里写成寄存器直通（不复读内存），
窗口变小到几乎测不出；**不能**拿 -O0 一次的 lost=1 说「必丢」。对照的 `++counter` 用 volatile 实测 583235/636324/595764
（应 2000000，每次远小于目标）——这一条才是稳定可测的丢更新实锤。e17 也是 C++26 才能编：-std=c++20 下
`atomic<int>` has no member `fetch_max`（报错实测，PM 复核时遇到）。）

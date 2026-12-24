<!-- doc-class: normative -->
# is_lock_free / is_always_lock_free 调研 + 38 类型实测 + cppreference 例子重写（2026-12-24）

操作员批评 `cpp/atomic/atomic_ref/is_lock_free` 我的例子（192469）太肤浅：只测了一个 `int`。
要求：多测几个类型（int/double/long/自定义 struct）比较；查标准委员会文档解释"为什么会 lock-free"；
is_always_lock_free 的条件是什么；不同 OS 是否有不同要求；把所有基本类型和几个 struct/class 都测一遍。

## 一、已提交的修改（cppreference，账号 Nickhuang99）
| revid | 时间 (UTC) | 内容 |
|---|---|---|
| **192688** | 2026-12-24T04:04:52Z | 重写 Example：9 个类型（int/double/void*/long double + 5 个自定义 struct，大小 1/3/4/12/16 字节），逐行打印 size、required_alignment、is_always_lock_free，再演示 is_lock_free()。36 行，GCC 16.2 -std=c++20 实测输出即页面 |output= |
| **192689** | 2026-12-24T04:05:13Z | Notes 补一段：什么决定 lock-free（大小/对齐、P0152R1、x86-64 典型 1/2/4/8 字节整型与指针与 float/double、16 字节在 GCC 上 false、required_alignment 可能大于 alignof） |

## 二、标准条文（逐字，来自本地 ISO 草案 2026-12-02）
- **[atomics.lockfree]/1**：`ATOMIC_..._LOCK_FREE` 宏：0 = never lock-free，1 = sometimes lock-free，2 = always lock-free。
- **[atomics.lockfree]/2**：hosted 实现上，至少有一个 signed integral 特化（及对应 unsigned）是 always lock-free。
- **[atomics.lockfree]/3**：同一类型所有 atomic 对象的 is_lock_free() 结果相同。
- **[atomics.lockfree]/4**：非 lock-free 的原子操作视为可能阻塞。
- **[atomics.lockfree]/5**（Recommended practice）：lock-free 操作也应 address-free（可跨进程共享内存通信）。
- **[atomics.ref.ops]/1**：`required_alignment` 是对象被 atomic_ref 引用所需的对齐，**至少 alignof(T)**；实现可以取比 alignof(T) 更大的值以保证所有 atomic_ref<T> 对象上的操作 lock-free（Note 1）。
- **[atomics.ref.ops]/3**：`is_always_lock_free` true 表示该 atomic_ref 类型操作 selalu lock-free。
- **[atomics.ref.ops]/4**：`is_lock_free()` 返回 true 表示该 atomic_ref<T> 类型上所有对象的操作 lock-free。
- **[atomics.ref.ops]/5**：构造函数前置条件：被引用对象对齐到 `required_alignment`（不是运行时检查，违反即 UB）。
- **[atomics.ref.generic.general]/2**：`is_trivially_copyable_v<T>` 为 false 则程序 ill-formed。
- **[atomics.types.operations]/4 + Note 2**：atomic<T>::is_always_lock_free 与对应 `ATOMIC_..._LOCK_FREE` 宏一致；Note 3：is_lock_free 与 is_always_lock_free 对同类型一致。
- **P0152R1**（constexpr atomic<T>::is_always_lock_free，2016-03-02，Olivier Giroux / JF Bastien / Jeff Snyder）：
  提出原因原文："There is poor support for static determination of lock-freedom guarantees ... "
  "The ATOMIC_..._LOCK_FREE macros ... are little more than a consolation prize because they do not work
  with an arbitrary type T (as the C++ native std::atomic<T> library intends) and they leave adaptation for
  generic programming entirely up to the developer." → 加 static constexpr 版本给 SFINAE/static_assert 用。

## 三、为什么会 lock-free / is_always_lock_free 的条件（回答操作员"我是不理解的"）
标准把 **"哪些类型 lock-free" 完全交给实现（implementation-defined）**——它不规定 OS 差异，规定的是
"这个实现 + 这个编译目标"上 CPU 是否有一条指令能原子地完成该大小的读-改-写：
- x86-64 所有普通指令都能原子操作 1/2/4/8 字节 → 整型、指针、float/double 以及"大小是 1/2/4/8 字节的
  trivially copyable struct" 都是 always lock-free。
- 16 字节在 x86-64 只有 `cmpxchg16b`（不是所有 x86-64 都有，所以要 -mcx16 / -march=…）→ 实现有两种选择：
  GCC 在 2017 年讨论（Richard Henderson "−mcx16 vs. not using CAS for atomic loads"）选了让
  `__atomic_*_lock_free(16)` 返回 false，并把 16 字节原子操作走 libatomic 调用（我实测 GCC 16.2 加
  `-mcx16` 仍 always=0、汇编是 `call __atomic_compare_exchange_16`）；clang 相反：`-mcx16` 下
  always=1 且汇编直接出 `cmpxchg16b`。**同机器同 CPU，GCC false / clang true —— 这是实现选择差异，不是硬件差异**。
- 非 2 的幂大小（3/5/6/7/12/24/32 字节）硬件没有对应原子指令 → 返回 false（用锁或 libatomic）。
- 对齐：`required_alignment` 可能大于 `alignof(T)`（16 字节 struct alignof=8 但 required_alignment=16），
  构造 atomic_ref 时**必须**对齐到它，否则 UB（[atomics.ref.ops]/5）。
  实测：libstdc++ 16.2 的 is_lock_free() 只看 sizeof 与 required_alignment（编译期常量），不看对象实际地址
  —— 故意把 int 对象放到 base+1 未对齐地址，`is_lock_free()` 仍返回 1（与 [atomics.lockfree]/3
  "同类所有对象结果相同" 一致）。所以"按地址判断"这条路标准不允许。
- 是否不同 OS 要求不同？标准不按 OS 分。实测 clang-17 `--target=` 跨平台（-dM 看宏）：
  x86_64/i386/aarch64/armv7/riscv64/powerpc64le/s390x/wasm32/hexagon/bpf/sparc64 的 BOOL/INT/LONG/LLONG/POINTER 全 = 2；
  **mips-unknown-linux-gnu 的 LLONG = 1（sometimes lock-free）**；**avr、msp430 全 = 1**（8 位机）。
  → 差异来自"目标架构 + 编译器"，不是 OS。

## 四、38 个类型的实测（GCC 16.2.0 -std=c++20 -O2；evidence/is_lock_free_38types.cpp）
5 个编译器输出逐字节相同（md5 `4d111562db1f6db8dfafbc55c8d04fee`）：
g++ 16.2.0 / g++ 11.4.0 / clang 13.0.1 / clang 17.0.6 / clang 23.1.7（clang 需 -latomic 才链接）。

**总是 lock-free（26 个）**：bool、char/signed char/unsigned char、char16_t、short/unsigned short、
wchar_t、char32_t、int/unsigned int、long/unsigned long、long long/unsigned long long、float、double、
void*、int*，以及 struct S1{char}、S2{short}、S4{int}、S8{ll}、S8a4{int, int}（size 8 align 4）、
WithFloat、WithDouble、WithPtr。

**不是 always lock-free（12 个）**：`long double`（size 16）、S3{char[3]}、S5{char[5]}、S6{char[6]}、
S7{char[7]}、S12{int[3]}、S16{ll,ll}、S16a{int[4]}、S24{ll,ll,ll}、S32{ll×4}、A16{alignas(16) char[16]}、
A32{alignas(32) char[32]}、Packed{char,int}（packed 后 align 1）、`__int128`（同 16 字节）。
其它测量：`required_alignment` 对 S16（alignof=8）= 16、S8a4（alignof=4）= 8；对 3/12 字节 struct =
alignof。`atomic<T>::is_always_lock_free` 与 `atomic_ref<T>::is_always_lock_free` 在全部 38 类型上一致。
`__atomic_always_lock_free(1/4/8/16, 0)` = 1/1/1/0；`-mcx16`/`-march=x86-64-v2/v3/native` 下 GCC 的 16 仍 0，
clang 的 16 变 1。

## 五、cppreference 页面 Example 输出（页面 |output= 逐字，GCC 16.2 实跑）
```
int: size=4, required_alignment=4, is_always_lock_free=true
double: size=8, required_alignment=8, is_always_lock_free=true
void*: size=8, required_alignment=8, is_always_lock_free=true
long double: size=16, required_alignment=16, is_always_lock_free=false
One: size=1, required_alignment=1, is_always_lock_free=true
Three: size=3, required_alignment=1, is_always_lock_free=false
Four: size=4, required_alignment=4, is_always_lock_free=true
Twelve: size=12, required_alignment=4, is_always_lock_free=false
Sixteen: size=16, required_alignment=16, is_always_lock_free=false
atomic_ref<int>::is_lock_free(): true
```
parse 复核 revid 192689 渲染完整（pre count 2）。`action=query` 回读确认。

# 5W1H 报告：cpp/atomic/atomic/fetch_max（revid 193089）

- example 源码：`study/2026-12-27/examples/ex27_atomic_fetch_max.cpp`（344 B）
- 页：https://en.cppreference.com/w/cpp/atomic/atomic/fetch_max

## 1. Why —— 委员会为什么引入它

- 提案原文（**P0493R4《Atomic minimum/maximum》2022-11-12，§4 Background and motivation**，已 pdftotext 核对）：
  「Atomic maximum/minimum operations (fetch-and-max, fetch-and-min) have a history almost as long as atomic addition …
  and have also been implemented in various hardware architectures but are not currently standard in C and C++. This proposal fills the gap in C++.」
  用途列举同上段：
  - "optimal implementation of lock-free shared data structures - as in the motivating example later in this paper"
  - "reductions in data-parallel applications: for example, OpenMP supports maximum as a reduction operation"
  - "recording the maximum so far reached in an optimization process, to allow unproductive threads to terminate"
  - "collecting statistics, such as the largest item of input encountered by any worker thread."
- 为什么必须是**原子 RMW**（提案 §5 "The problem of conditional write"）：
  用 `load` 再 `compare_exchange_weak` 的 CAS 循环可以实现，但提案选择 read-modify-write 语义
  （§5 原文 "we have decided to use read-modify-write semantics for the proposed atomic minimum/maximum"），
  因为无条件 store 会让所有写者抢 cache line 独占权（"may result in excessive writer contention"），
  而硬件（POWER）的 read-and-conditional-store 可在其之上以很小代价实现 RMW。
- **没有它会怎样（实测反例，`/tmp/5w1h/max_det.cpp`，g++16.2 -std=c++26 -O2 -pthread，连跑 3 次同结果）**：
```
load-compare-store with interleaving: best = 9 (expected 100)
fetch_max with the same interleaving: best = 100 (expected 100)
```
  线程 A 读 `best`=5 后，线程 B `store(100)`，A 再 `if (9 > 5) best.store(9)` → 100 被 9 覆盖（丢更新）。
  用 `best2.fetch_max(9)` 做同样交错 → 得 100。**这就是 fetch_max 防止的东西**：load-compare-store 的窗口。
  另一个实测（`max_race.cpp`，四线程 × 200000 次 load/store max）：-O2 下多半跑出 800009（窗口小），
  **不**是稳定丢更新；加了 yield 的版本（`ex39_atomic_ref_fetch_max.cpp` 同构）才会出现 600000/400000/200000
  ← 这条口径必须写清（-O2 寄存器化）。
- 标准正文（本地草案 [atomics.types.int]/6-9）：
  「Effects: **Atomically replaces** the value pointed to by this with the result of the computation … These operations are
  **atomic read-modify-write operations** ([intro.multithread]).」
  「Remarks: **Except for fetch_max and fetch_min**, for signed integer types the result is as if … converted to unsigned …」
  「For fetch_max and fetch_min, the maximum and minimum computation is performed as if by max and min algorithms ([alg.min.max])」。
  → 这是 fetch_max 与别的 fetch_* 的**语义差别**：有符号类型上 fetch_add 等按无符号回绕，fetch_max 按 `std::max` 的序。

## 2. What —— 它到底是什么

- `integral-type atomic<integral-type>::fetch_max(integral-type operand, memory_order order = seq_cst)`（C++26，[atomics.types.int]）；
  返回**操作前**的值（[atomics.types.int]/7）；计算等价 `std::max(*this, operand)`（/9）；对 volatile 重载要求 `is_always_lock_free`（/5）。
- 语言版本门槛：**C++26**（g++ 16.2 下 `-std=c++20` 实测 `error: 'struct std::atomic<int>' has no member named 'fetch_max'`，要 `-std=c++26`）。
- 还有非成员 `std::atomic_fetch_max` 与 C++26 的 `atomic_ref<T>::fetch_max`（[atomics.ref.int]）。

## 3. Where —— 在这里用

- 头文件 `<atomic>`；类型 `std::atomic<int>` 等整数特化（[atomics.types.int]/1），以及 C++26 的 `atomic_ref<T>`。
- 相邻：`fetch_min`（对称）、`fetch_add`/`fetch_and`（有符号按无符号回绕，见 /8 的 Remarks）、
  `store_max`（C++26 的 atomic_ref 非返回旧值的版本）、P3008 的浮点版本 `fetch_min/max`（语义不同：NaN 处理另议）。
- 边界：对指针类型在 P0493R4 §10 另有讨论（本报告不展开）。

## 4. When —— 什么时候用 / 不要用

- 正例：多线程各自报告一个候选最大值并想留下全局最大（统计最大输入 / 优化过程上界 / 无锁队列的 back 指针，提案 §7 的锁自由队列例子）。
- 反例（不要这样）：用 `if (v > x.load()) x.store(v);` 当最大值更新 —— 实测会丢更新（上面 `best=9` 的实测）。
- 另一个反例：把 `fetch_max` 当成「**有符号**也要回绕」的 fetch_add 类操作 —— [atomics.types.int]/8 明确把 fetch_max/fetch_min 排除在无符号回绕规则外。

## 5. Who —— 谁是读者

- 写多线程原子统计/归约的人；以为「原子变量只有 fetch_add」的人。
- 看完能带走：fetch_max 是 RMW 原子操作 + 语义等价 std::max；C++26 才有；它防的是「读—比—写」的竞态丢更新。

## 6. How —— example 怎么说明观点

- ex27（344 B）内容只有：`atomic<int> x{5}` → `fetch_max(9)` 返回 prev=5、x=9 → `fetch_min(4)` 返回 prev=9、x=4。输出：
```
before: 5
prev: 5 after: 9
prev: 9 after: 4
```
  - 它说明：返回值是**旧值**（对应 /7 Returns），操作后值取 max/min（对应 /9）。
  - **缺点（诚实，按规范 §二.2/2.3）**：**没有对照**（没有 load-compare-store 的丢更新反例）、**不可空转**这一条过不了
    （这三行输出换两句 `int y = max(x,9); x = y;` 也能产生同样结果 —— example 看不出「原子/RMW」这个要点）。
- 实测：`g++ -std=c++26 -O1 ex27_atomic_fetch_max.cpp` 得上面三行；
  `g++ -std=c++20` 编译不过（`no member named 'fetch_max'`）；`max_det.cpp` 得 9 vs 100 的对照。
- 诚实边界：只测 g++16.2.0（-std=c++26）；clang 未测（clang 17 无 C++26 atomics）；不覆盖 P3008 浮点语义。

## checkpoint

- P0493R4 §4/§5 已逐字核（pdftotext）；§7 锁自由队列例未逐行读。
- 我自己 12-28 的重写版（fetch-max-rewrite/ex39）**未提交**（Cubbi 193255 重写了两页），故页面 example 仍是 344 B 这版；
  本报告如实指出它的不足（无对照、可空转）→ 是否申请改页面由 PM 判。

## 7. 更正与重写草案（2026-12-28 18:00，PM F5 裁决后）

PM 判 F5：ex27（344 B）无对照、可空转 → 重写 example 加对照。草案 `/tmp/5w1h/fetch_max_new.cpp`
（g++16.2 -std=c++26 -O2 -pthread，连跑 3 次同结果）：
```
load-compare-store: 9 (lost the 100)
fetch_max         : 100 (kept the 100)
```
- 做法：单线程确定性交错（thread A 读 5 → 等 thread B store(100) → A 若 9>5 则 store(9)；第二段同交错用 fetch_max）——
  不依赖竞态抖动（先用原子 step 变量同步顺序，A 的读在 B 写之前）。
- 对照：(a) 朴素 load-compare-store 丢更新 vs fetch_max 保留 100；
  可选 (b) `fetch_add` 有符号按无符号回绕（[atomics.types.int]/8 Remarks），**未进**这版草案。
- 未提交；等 PM 点头。

## 8. 18:30 事实更正：现页 example 已非我的 344B 版（Cubbi 193123）

API 回读（cpp/atomic/atomic/fetch_max 修订列表）：
```
193123 2026-12-26T22:45:46Z Cubbi 4902 /* Example */ something that actually needs atomicity
193089 2026-12-26T22:05:19Z Nickhuang99 4679 Add example (fetch_max/fetch_min)
```
→ 现页 example 是 Cubbi 的 peak_queue_depth + std::jthread 8 worker 版，我的 ex27 已不在页面。
本报告前 7 节对 ex27 的 F5 批评（无对照/可空转）仍然成立但**已不指向现页**；
对现页的补充建议与替换文本见同目录 replacements-for-pm.md §2（推荐选项 A：不动；选项 B：Notes 补反例一句）。

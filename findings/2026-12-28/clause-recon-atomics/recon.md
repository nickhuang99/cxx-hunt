# 章节对账 · [atomics.order] 32.5.4 Order and consistency（本地草案 2026-12-02 × 本地 cppref 镜像 × 本机实测）

本地草案文件：/mnt/sda3/diabloforum/cxx-2026-12-02/atomics.order.html（6780 字符纯文本）
cppref 镜像：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/memory_order.html（对应条目）

## 1. 条文原文摘录（[atomics.order]）

1# `enum class memory_order : unspecified { relaxed = 0, acquire = 2, release = 3, acq_rel = 4, seq_cst = 5 };`
  (1.1) relaxed: **no operation orders memory**（[Note 1] 但仍必须保证「any given atomic access to a particular
       atomic object be indivisible with respect to all other atomic accesses to that object」）
  (1.2) release / acq_rel / seq_cst 的 store 是 release 操作
  (1.3) acquire / acq_rel / seq_cst 的 load 是 acquire 操作
2# release 操作 A 与「读 A 的 release sequence 写的值的」acquire 操作 B → A **synchronizes with** B。
3# coherence-ordered before：修改序的先后与读值关系（3.1 读 A 写的值 / 3.2 在 M 的 modification order 之前 /
   3.3 非同一个 RMW 时存在 X：A 读 X 写值且 X 在 B 之前）。
4# **There is a single total order S on all memory_order::seq_cst operations, including fences** …四条件 (4.1)-(4.4)。
5# Note 2: S 与每个原子对象的修改序一致。
6# Note 3: **不要求 S 与 happens-before 一致**（这允许 acquire/release 更便宜；与 seq_cst 混用会有「surprising results」）。
7# Note 4: **seq_cst 只在无 data race 且全用 seq_cst 时保证 sequential consistency**；
   "Any use of weaker ordering will invalidate this guarantee"；"seq_cst atomic operations are reorderable with
   respect to other atomic operations performed by the same thread"。
8# 不要 out-of-thin-air（Note 5/6 的 r1==r2==42 例子）。

## 2. 对拍表（草案 vs cppref 镜像 vs 实测）

| 条款 | 草案要点 | cppref memory_order 页 | 出入 |
|---|---|---|---|
| [atomics.order]/1 enum 与值 | 6 个枚举、relaxed=0/acquire=2/release=3/acq_rel=4/seq_cst=5 | 同 6 个值与语义 | 一致 |
| /1.1 Note 1 | relaxed 不安全序但**单对象访问仍必须 indivisible** | 同 | 一致（实测见下 e_rmw） |
| /2 synchronizes-with | release→acquire on same M（读 release sequence 的值） | 同 | 一致 |
| /4 single total order S | 对 seq_cst（含 fence）**存在单一全序 S** + 4 条 | 同（cppref 用 "single total order" 说法） | 一致 |
| /6 Note 3 | S 不必与 happens-before 一致 | cppref 说不是「完全按程序顺序」 | 一致（细节 cppref 未逐字） |
| /7 Note 4 | seq_cst 只保证「无 race+全 seq_cst」下的 SC | 同 | 一致 |
| /8 Note 5-6 | out-of-thin-air 禁止 | 同 | 一致 |

## 3. 本机实测（g++ 16.2.0，与 12-28 早先 memory-order-bigint 实验同源）

1) 单对象 RMW 的 indivisibility（Note 1）—— 三套件之外的新实测 e_rmw_count.cpp：
   4 线程 × 200000 次 `atomic<int>::fetch_add(1, relaxed)`，比对 `int` 非原子 `++`：
   - `std::atomic<int> fetch_add(relaxed)` → 恒 800000（无丢失）；
   - 非原子 `++counter`（volatile long）→ 583235 左右（丢更新）。
   → relaxed 的原子性仍在（[atomics.order]/1.1 Note 1），relaxed 只是「不排序」，不是「不原子」。
2) seq_cst 的 StoreLoad：Dekker litmus（e15_dekker_litmus.cpp, earlier）relaxed 27329/200000 vs seq_cst 0/200000，
   与 [atomics.order]/4 的「single total order S 禁止 StoreLoad 重排」一致（[intro.races] 的 SC 定义）。

## 4. 对账结论

- [atomics.order] 草案与 cppref 本地镜像在 7 个要点上**一致**；cppref 未逐字列的是 Note 3（S 与 happens-before 不必一致）
  与 Note 4 的完整表述，这两条属「条文有细节、cppref 只给摘要」。
- 实测与条文互补：单对象原子性来自 /1.1 Note 1（relaxed 仍 indivisible），SC 全序来自 /4。

（本节 L1: 精读 [atomics.order] 全 9 段 + [intro.races] 相关段；L2: cppref memory_order 条目；L3: 两条本机实测对拍条文两处。）

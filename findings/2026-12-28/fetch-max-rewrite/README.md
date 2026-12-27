# ex39/ex40（atomic_ref fetch_max/fetch_min）重写草案 —— 先给 PM 复核，未提交 cppreference

## 为什么旧版（revid 193244 / 193245）要重写

旧版只写了「调用 fetch_max 得到 prev=5 → value=9」，没有回答「它防止了什么」。
按 nick 的话：先理解 memory order / 原子性边界，再写 atomic 的例子。

## 这一版回答的两个问题

1. **fetch_max 防止什么**：非原子的 max 更新 `int cur = maxv; if (v > cur) maxv = v;` 是 load-compare-store，
   四线程并发时会丢更新。本机 g++ 16.2.0 -std=c++26 -O2 实测（new-examples-outputs.txt）：
   连跑三次 plain max = 200000 / 600000 / 600000（应 800000）；
   同规模 `std::atomic<int>::fetch_max(v, relaxed)` = 800000 三次全对，`is_lock_free()=1`。
   （口径：plain 版是**竞态**，不是必丢；不加 yield 时 -O2 多半跑不出（编译器把 load 寄存器化），
   加 `if (i % 64 == 0) std::this_thread::yield();` 让窗口变大后三次都丢。）
2. **为什么必须 RMW 原子**：`fetch_max` 是单对象的 read-modify-write —— 要么把更大的值装进去，要么不动；
   拆成「读—比—写」三步就有两个线程读到同一个 cur 的窗口（上面的 200000 就是它）。
   `atomic_ref<Big>` 那种 16B 对象 `is_lock_free()=0`（锁实现）的对照已在 findings/2026-12-28/memory-order-bigint/answers.md。

## 提交方案（请 PM 选）

- 方案 A（建议）：**替换**旧 example 块 —— 用 `action=submit` 改 cpp/atomic/atomic_ref/fetch_max 与 fetch_min 两页现有的 example 块
  （替换后旧 revid 193244/193245 自动成为历史版本，无需单独撤回）。新 revid 出来后再报。
- 方案 B：不替换，另在页面的 Notes 加一段说明（不推荐，等于页面上同时有两种讲法）。
- 方案 C：撤回（revert）旧 example 回到空 example，以后再说（不推荐，页面会退回到没有例子）。

## 文件

- ex39_atomic_ref_fetch_max.cpp（新：plain max 竞态 + atomic fetch_max 对照 + is_lock_free）
- ex40_atomic_ref_fetch_min.cpp（新：fetch_min/fetch_max on atomic_ref<int> + is_lock_free=1）
- new-examples-outputs.txt：g++ 16.2.0 -std=c++26 -O2 三次实跑原样输出
- 两例都 `grep -c '}}' = 0`（未被 {{example}} 模板截断），`-std=c++26` 才能编（-std=c++20 fetch_max 不存在）。

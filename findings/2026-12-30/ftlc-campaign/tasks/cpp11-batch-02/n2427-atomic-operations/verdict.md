# n2427-atomic-operations — Atomic operations (N2427) — DIFF

**判定：DIFF**

- **规范/文档**：N2427；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic.html`、`/atomic/atomic_compare_exchange.html`、`/atomic/atomic_fetch_add.html`、`/atomic/ATOMIC_FLAG_INIT.html`。
- **为什么引入**：C++03 没有内存模型与原子类型；N2427 提供 `std::atomic<T>`、`std::atomic_flag`、`memory_order`、CAS 等，是可移植无数据竞争并发的基础。
- **正面用例**：`case.cpp` 覆盖 CAS(strong/weak)、fetch_add/fetch_sub、exchange、前后置 ++/--、memory_order、`atomic_flag`（ATOMIC_FLAG_INIT/test_and_set/clear）、`atomic<T*>` 指针算术、`atomic<bool>`、`is_lock_free`/sizeof。
  三方 cc=0，run rc=0，输出逐字节相同（md5 e3332a3f29ceced33df7a8d5a9a85fa8）：`cas=1 exp=10 old=20 oldx=25 inc=7,9 now=9` / `flag=0,1,0` / `ap=3` / `relaxed=123 old=123 now=100` / `weak_ok_atomic_effect=1 val=60` / `ab=1,0` / `lockfree_int=1 size=4`。
- **反例/边界**：
  - `ext_atomic_copy.cpp`（拷贝构造 atomic）三方 cc=1 拒 — 一致。
  - `ext_atomic_assign.cpp`（`a = 5; int v = a;`）三方 cc=0 run=5 — 一致。
  - `ext_atomic_flag_init.cpp`（文件级 `atomic_flag f = ATOMIC_FLAG_INIT;`）三方 cc=0 run=0 — 一致。
  - **DIFF**：`repro_atomic_nontrivial.cpp` — `std::atomic<S>`（S 有用户构造/析构，非 trivially copyable）：gcc（libstdc++ 16.2.0）`static assertion failed: std::atomic requires a trivially copyable type`（cc=1），clang（系统 libstdc++ 11 头）同类 static_assert 失败（cc=1），**ftlc cc=0** 编译通过、run rc=0。`[atomics.types.generic]` 要求 T trivially copyable — 属 ftlc 内嵌库镜像缺 static_assert 的缺口。
- **FTM**：N2427 无 `__cpp_` 宏。
- **查重**：见 `dedup-search.txt`（`atomic trivially copyable` 0；一次查询超时/限流）→ 无重复；草案 `issue-draft.md`。
- **判定：DIFF**。

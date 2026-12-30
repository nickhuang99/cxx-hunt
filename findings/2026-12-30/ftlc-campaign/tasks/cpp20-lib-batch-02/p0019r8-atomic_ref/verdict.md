# p0019r8-atomic_ref — 支持

**feature**：std::atomic_ref · **paper**：P0019R8
- **规范/为什么引入**：cppreference `atomic/atomic_ref.html` + P0019R8: `std::atomic_ref<T>` gives atomic operations on an existing non-atomic object (required_alignment, fetch_add, exchange, compare_exchange). Introduced for lock-free atomic access to plain data without wrapping it in std::atomic.
- **用例**：`case.cpp`: `alignas(8) int arr[3]`; `atomic_ref<int>` fetch_add / exchange / compare_exchange_weak on a struct member `long`, `required_alignment` divisibility check; prints results.
- **实测**：three-way identical: cc=0, run_rc=0, md5 6a6ccdcd1dbc09874817777c5cc5f519 (`old=10 arr0=15 prev=30 arr2=99 lockfree=1|box=42 ok=1|1|`).
- **判定**：支持。
- **DIFF 记录**：Case passes three-way. NOTE: a padded-struct `atomic_ref<X>::compare_exchange_strong` differs (ftlc 0 3 4 vs gcc/clang 1 5 6) — that exact repro is already filed as issue #994 item 2 (atomic_ref compares padding), so recorded under P0528R3 / issue-draft.md, not re-filed.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；`uname -sr`: Linux 5.15.0-185-generic；三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）。

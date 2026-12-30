# p0972r0-chrono-noexcept — <chrono> zero(), min(), and max() should be noexcept (P0972R0)

**判定：支持**

- **规范**：cppreference `chrono/duration/zero.html`（及 min/max、duration_values）；ISO `[time.duration.nonmember]`/`[time.duration.times]`；P0972R0。
- **为什么引入**：duration/duration_values 的 zero/min/max 只是返回常量，不应有异常规格，标 noexcept 后可用于 constexpr/不抛路径。
- **正例**：case.cpp：`static_assert(noexcept(duration<int>::zero/min/max))`、`duration_values<int>`、`seconds/milliseconds/nanoseconds` 的 zero/min/max 共 9 条 noexcept 断言全部通过；constexpr 求值并打印；三方 cc=0 run_rc=0，stdout md5 6345142570d927d201f606f1175a2aed 一致（`z=0 lo=-2147483648 hi=2147483647`）。
- **边界/负例**：`duration<int>::min()/max()` 极值三方可比。
- **FTM**：`__cpp_lib_chrono` 三方同为 201907L；P0972R0 无独立宏。
- **结论**：支持。

# p0184r0-range-for-differing-begin-end — 支持

**判定：支持**

- **规范**：P0184R0（Differing begin and end types in range-based for）；cppreference `language/range-for.html`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/range-for.html`）。
- **为什么引入**：C++17 前 range-for 要求 begin/end 返回同一类型，无法支持哨兵迭代器；P0184R0 改为分别用 `auto&& __begin = begin-expr; auto __end = end-expr;`，把结束条件统一为 `__begin != __end`。
- **用例**：`case.cpp` 定义 `begin()` 返回 `It`（迭代器）、`end()` 返回 `Sentinel`（哨兵，不同类型），并用 `operator!=(It, Sentinel)` 驱动 range-for，边界包含空/整段遍历、临时对象与命名对象。附加 `edge/e5_range_adl.cpp`（ADL 找到的 `It begin(R)` 与 `int end(R)`，输出 `s=16`）与 `edge/i5_range_begin_end_stats.cpp` 三方输出一致。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 96603316184d186ef6457472ed33c6ec，`sum=100 / prod=240000`）。
- **FTM 注记**：`ftm_probe.cpp` 输出 `__cpp_range_based_for=202211`（ftlc，即使在 -std=c++17/c++14）vs `201603`（gcc/clang）—— ftlc 在所有标准模式下定义同一（C++23）值；行为不受影响，记录为 FTM 差异。
- **判定：支持**。

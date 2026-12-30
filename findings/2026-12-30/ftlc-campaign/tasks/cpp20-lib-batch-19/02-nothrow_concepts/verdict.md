# 02-nothrow_concepts — std::ranges no-throw-input-iterator / no-throw-forward-iterator / no-throw-sentinel-for / no-throw-input-range / no-throw-forward-range

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/ranges/nothrow_concepts.html`（exposition-only concepts since C++20）；规范：ISO C++20 [specialized.algorithms] (exposition-only)；提案 P0896R4 / [specialized.algorithms]
- **为什么引入**：给 `ranges::uninitialized_copy/move/fill/...` 提供无异常版本的迭代器/哨兵/range 约束：要求解引用是左值引用指向 `value_type`、操作不抛异常，以便实现可放心搬移（relocate）而不用做异常回滚路径。它们是 exposition-only，不在命名空间中。
- **用例**（`case.cpp`）：手写 `LvIt`（解引用 `int&`）满足 `input_iterator` 与 `sentinel_for<LvIt,LvIt>`、`PrIt`（解引用 prvalue `int`）不满足左值引用要求；`LvRange` 是 `input_range`；调用 `std::ranges::uninitialized_copy(r, d)` 与 `std::ranges::uninitialized_fill(begin,end,9)`，`ranges::destroy` 回收。
- **实测**：case.cpp 三方 cc=0 run=0 md5 8ab91b94d4c75f127f6aaf710d16f1e4 一致（`copy=4,5,6 in_ok=0 lv=1|fill_boundary=9,1|`）。
- **备注**：五个概念是 exposition-only（标准不要求可命名），不能在代码里直接 `requires` 其名字；穿透性验证走它们唯一可观测的落点——`ranges::uninitialized_*` 重载选择与运行结果。三方一致。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC

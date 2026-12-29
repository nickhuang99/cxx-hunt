# p0017r1-aggregate-base-classes — 支持

**判定：支持**

- **规范**：P0017R1（Aggregate classes with base classes）；cppreference `language/aggregate_initialization.html`。
- **为什么引入**：C++17 前聚合类不能有基类，带基类的简单数据结构无法用花括号初始化；P0017R1 放宽为允许公开非虚基类，直接基类成为聚合元素且在数据成员之前。
- **用例**：`case.cpp` 用 `static_assert(std::is_aggregate<...>)` 检查 `Derived`(有公开基类) 是聚合、`Priv`(私有基类)/`Virt`(虚基类)/`Ctored`(用户提供构造) 不是聚合；并用三种花括号写法 `{{1},2}`、`{Base{3},4}`、花括号省略 `{1,2}` 初始化，多基类 `Multi{{5},{6},7}`。附加 `edge/e7_agg_nsdmi.cpp`：基类与派生类带 NSDMI，三方输出 `1,2,3 5,0,0` 相同。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 7eb905f1e6a8b0f7a86635999e543f20，`d1=1,2 d2=3,4 d3=1,2` / `m=5,6,7`）。
- **FTM**：`__cpp_aggregate_bases` ftlc=201603L 与 gcc/clang 相同。
- **判定：支持**。

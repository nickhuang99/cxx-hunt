# p0848r3-conditionally-trivial-smf — 判定: 支持

**feature**: Conditionally trivial special member functions (FTM)*
**paper**: P0848R3

**特性**：P0848R3「Conditionally trivial special member functions」（C++20；FTM `__cpp_concepts` 202002L）。**为什么引入**：带 requires 的默认ed 特殊成员函数当约束满足时保持 trivial（cppreference `language/default_constructor.html`、`language/class_template.html`；DR 表见 `compiler_support/20.html` P0848R3）。

**case.cpp**：模板类中带 `requires true` / `requires (sizeof(T)==4)` 默认ed 构造/拷贝/赋值/析构，检查 `is_trivially_*`（A<int> trivial=1、C<int> 1、C<long long> 0、D<int> 拷贝非 trivial=0、D<short> 1）— 三方 cc=0 run=0，输出 `1 1 1 1 1 1 0 0 1|5 7`（md5 08dc9797320a8b378aedb6cce844fd0e）一致。

**反例 neg_false_constraint.cpp**（约束不满足的默认ed 默认构造）三方都 cc=1 拒绝（`constraints on a non-templated function` 类诊断）。

**判定：支持**。

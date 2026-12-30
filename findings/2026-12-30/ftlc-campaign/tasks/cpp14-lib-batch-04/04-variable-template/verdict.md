# 04-variable-template — 支持

**feature**：Variable template · **paper**：N3651 · **std**：C++14（[temp.variable]）· **page**：language/variable
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/variable_template.html`；N3651 为变量提供模板（此前只能写函数模板/类模板的 static 数据成员），让 `pi<double>`、按类型参数化的常量（如 numeric_limits 简写）与类型推导常量成为可能。
- **用例**：`case.cpp`：constexpr 变量模板 pi<T>（double/float 精度）、zero<T>（指针 nullptr 初始化）、非 constexpr 变量模板 counter<T>（每 T 一个实例）、静态数据成员模板 Limits<T>::max_value（ODR 使用）、成员变量模板 Holder<int>::conv<long>、decltype(pi<double>) const 检查。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `55ddc6e412fb4e9003da45815a6a35df` 三方一致 → **支持**。
- **探针**：`neg_redefinition.cpp`（同名变量模板重复定义）三方 cc=1 都拒。
- **备注**：FTM 无宏。语言侧另有 cpp14-lang-batch-01 06-variable-templates（支持）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。

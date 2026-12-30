# p2738r1-constexpr-cast-from-void — P2738R1 constexpr cast from void* (FTM)*

**判定：DIFF**

- **规范依据**：P2738R1（C++26）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.static.cast.html` [expr.static.cast]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`（__cpp_constexpr_cast_from_void 202306L）/ `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/static_cast.html`
- **为什么引入**：让 constexpr 里可以把 void* 转回原类型，实现 constexpr 类型擦除（如 constexpr std::any/variant 内部指针）。
- **正例** `case.cpp`：`constexpr int n = 5; constexpr const void* vp = &n; constexpr const int* ip = static_cast<const int*>(vp); static_assert(*ip == 5);` 三方 cc=0、run_rc=0、stdout `5`（md5 `1dcca23355272056f04fe8bf20edfce0`）一致。
- **反例（DIFF）** `neg_dissimilar.cpp` / `min.cpp`：`constexpr int x = 1; constexpr const void* p = &x; constexpr const char* q = static_cast<const char*>(p);`——P2738R1 只允许转到「指向类型与对象类型相似（similar）」的指针；int→const char* 不允许。
  gcc 16.2：`error: cast from 'const void*' is not allowed in a constant expression because pointed-to type 'const int' is not similar to 'const char'`（cc=1）；clang 23.1.7：`error: constexpr variable 'q' must be initialized by a constant expression`（cc=1）；**ftlc 0.5.5 cc=0**，程序运行 rc=0。
- **根因方向**：ftlc 对 constexpr 中 static_cast 从 void* 的目标类型相似性不做检查（接受全部 variant）。
- **查重**：`constexpr+static_cast` 9 命中全无关（#1146/#72/#1189/#865/#225/#873/#691/#208 等）；`constexpr+static_cast+void` 5 命中全无关。`void*+constexpr` 查询遇 GitHub 匿名限流（403）已如实记录 → 未见重复。
- **结论**：正例=支持，ftlc 放宽相似性检查 → **DIFF（候选 bug）**；FTM `__cpp_constexpr_cast_from_void` 未定义（#701）。
- **FTM**：__cpp_constexpr_cast_from_void: ftlc 未定义（gcc/clang 有）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。

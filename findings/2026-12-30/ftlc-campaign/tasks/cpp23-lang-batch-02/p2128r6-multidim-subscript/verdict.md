# p2128r6-multidim-subscript — 支持

**判定：支持**

- **规范**：P2128R6（Multidimensional subscript operator）；cppreference `language/operator_member_access.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/operator_member_access.html`，Built-in subscript operator / operator[] 多参数）；FTM `__cpp_multidimensional_subscript`（gcc 16.2/clang 23.1.7 = `202211L`，ftlc 0.5.5 = `202110L` → #701 类旧值）。
- **为什么引入**：多维容器（矩阵/张量/`mdspan`）此前只能用 `a[i][j]`（需代理对象）或 `operator()(i,j)`（写法不直观）；P2128R6 允许 `operator[]` 接受多个参数，`a[i, j]` 直接调。
- **用例**：`case.cpp`：`Matrix::operator[](int r, int c)`（const 与非 const 两个重载，`m[1,2]=9` 写、`cm[1,2]` 读）、`S::operator[](int a, int b)`、以及 `s[i, j]` 用常量下标。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
- **反例** `neg_builtin_array_comma.cpp`：内置数组 `int a[2][3]; a[1, 2]`（C++23 起逗号表达式语义变更，内置下标要求单参数）——三方 cc=1 全拒（gcc 警告 `-Wcomma-subscript` + 错误、clang `built-in subscript operator for type 'int[2][3]' expects exactly one argument`、ftlc `invalid conversion from 'int*' to 'int'`）。
- **判定：支持**（三方一致；FTM 值旧属 #701）。

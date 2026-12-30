# n2341-alignas — alignas (N2341) — 支持

**判定：支持**

- **规范/文档**：N2341；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/alignas.html`。
- **为什么引入**：C++03 只能用 `__attribute__((aligned))`/`__declspec(align)` 等编译器扩展指定对齐，不可移植；N2341 把 `alignas(常量表达式)` / `alignas(类型)` 纳入标准（同时配 alignof，见 n2341-alignof），用于缓存行对齐、SIMD/原子要求、内存池超对齐分配，以及对 struct 成员强制偏移。
- **正面用例**：`case.cpp` 覆盖 struct 对齐（`alignas(64) CacheLine`）、成员对齐（`Pair` 内 `alignas(16) int b`）、类型对齐（`alignas(double)`）、多重说明符叠加（`alignas(32) alignas(64) DoubleSpec`）、命名空间作用域与局部变量/局部数组声明上的 alignas，并实测 `sizeof/alignof/offsetof` 以及运行时实际地址 mod 对齐值。
  三方 cc=0，run rc=0，输出逐字节相同（md5 a7f57ac8e7733094bdcfffde28f591b0）：`sizeof=64,32,8,64 alignof=64,16,8,64` / `addr_mod=0,0,0,0,0` / `offsetof(Pair,b)=16 offsetof(CacheLine,c)=0` / `s=1 p=1,2,3 d=y ds=4`。即 ftlc 不仅语法接受，布局与运行时对齐也正确。
- **边界/反例**：`ext_bad_align3.cpp`（`alignas(3)` 非 2 的幂）三方 cc=1 拒；`ext_zero_align.cpp`（`alignas(0)` 被标准视为无效果）三方 cc=0；`ext_on_typedef.cpp` 与 `ext_weaker_align.cpp`（`alignas(1) int g` 弱于自然对齐）clang cc=1 拒而 gcc=0/ftlc=0 — gcc≠clang 属标准灰区（clang 当作 ill-formed/ignored 差异），非 ftlc 单独偏离，不计 DIFF；`alignas(16)` 放函数声明上：clang cc=1 拒、gcc 接受并忽略（warning），ftlc 报语法错 — 同样是 gcc 放宽的差异，不计 DIFF。
- **FTM**：`__cpp_alignas` 不被标准 feature-test 宏定义（cppreference feature_test 无此项）；本批无专属宏。详见 `../n2341-alignof/verdict.md` 关于 alignof 的部分。
- **结论**：三方一致，支持。

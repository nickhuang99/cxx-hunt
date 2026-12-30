# p1064r0-constexpr-virtual — 判定: 支持

**feature**: constexpr virtual function (FTM)*
**paper**: P1064R0

**特性**：P1064R0「constexpr virtual function」（C++20）。**为什么引入**：虚函数可声明 constexpr 并在常量求值中按已知动态类型分派（cppreference `language/constexpr.html`）。

**case.cpp**：`constexpr virtual int f()` 在 constexpr 函数里通过基类引用调用（`call(Der{})`=2、`call(Base{})`=1），运行时虚调用=2 — 三方 cc=0 run=0，输出 `2 1 2 1`（md5 b968b22632286f726149ee7c027a69de）一致。

**判定：支持**。

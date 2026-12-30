# 16-pseudo-destructors-lifetime — 判定: 支持

**Feature 论文**: P0593R6

**引入动机与本地文档**: cppreference language/lifetime.html（implicit object creation / pseudo-destructor）+ compiler_support/20.html；ISO [basic.life] / [obj.lifetime]（DR98 P0593R6）。引入动机：澄清 `malloc`/`memcpy` 等隐式创建隐式生存期对象，以及伪析构函数调用结束对象生命期。

case.cpp：placement-new + 显式析构、`malloc(sizeof(int))` 后写入（隐式对象创建）—— 三方 cc=0、run_rc=0、stdout `x=7|dtor 7|q=5|` md5 `bcdecf127dc7931d49ff78aa5a723e99`。
探针 n16a：`malloc` 分配 `struct P` 后写成员、`memcpy` 进 `unsigned char buf` 再读回 —— 三方一致输出 `2`。

**判定：支持**（三方一致；UB 边界无法从编译期区分，只测了标准明确为 well-defined 的路径与 `s.~S()` 伪析构，n16a 和 `neg_pseudo_dtor.cpp` 三方均 cc=0 如预期）。

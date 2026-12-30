# n2540-inheriting-constructors — 支持

**Feature**: Inheriting constructors — N2540 — ISO C++11 [namespace.udecl]（派生类 `using Base::Base` 继承基类构造函数）
**Why introduced**: C++11 前派生类需手写转发每个基类构造函数；`using Base::Base;` 一键继承（不继承默认构造、不带默认实参改写的隐式模板语义）。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/using_declaration.html`（"Inheriting constructors" 一节）；cxx-2026-12-02 [namespace.udecl]。

## 用例（穿透）
- `case.cpp`：`using Base::Base` 继承两参/单参 ctor（含 explicit）、派生类自带 NSDMI（`extra=5`）、二级继承 `using Derived::Derived`、拷贝构造显式派生、数组初始化。三方 cc=0 run=0，stdout 逐字节相同 md5 `ce1259cda26ff93200e39cab43dcbcee`（`d1=7 d2=23 extra=5 / e=9 / f=12 / copy=7 / arr=1,2`）。
- `inh_default_arg.cpp`（继承 ctor 保留基类默认实参 `B(int x,int y=5)` → `D(1)` 得 y=5）：三方一致 md5 `253bbef03037c299b9b2a5e76a682571`。
- `inh_no_default.cpp`（基类无默认 ctor → `D d;` ill-formed）：三方 cc=1 一致。
- `neg_conflict.cpp`（`struct D:B { D(int); using B::B; };`）：三方 cc=1 一致（gcc/clang 链接阶段报 undeclared，ftlc 报 declared but never defined——同一判据）。
- FTM：`__cpp_inheriting_constructors` ftlc=200802L vs gcc=clang=201511L → **known #701 类**（宏值旧），不重报。

## 判定：支持

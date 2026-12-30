# N1986 — Delegating constructors（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `a00439502736`，输出 `1 x 2 | 7 y 3 | 4 zz 9 | 11`）。

## 为什么引入（[why]）
C++98 要求每个构造函数重复初始化列表；C++11 允许构造函数在 mem-initializer 中调用同类另一个构造函数（[class.base.init]）。

## 用例
- `case.cpp`：`S() : S(1,"x",2)`、`S(int) : S(a_,"y",3)` 两级委托，`explicit T(int)` 委托，模板类内委托（外围探针）。
- `neg_cycle.cpp`（委托环 C()->C(int)->C()）：ill-formed（[class.base.init]）。gcc cc=0 运行无限递归（run=-11）；clang cc=1 编译期拒；ftlc 与 gcc 同（cc=0 run=-11）。三方都未给出合法程序，clang 更严格；ftlc 与 gcc 行为一致，不构成 ftlc 独有 DIFF。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 a00439502736。
FTM：`__cpp_delegating_constructors` 三方均 200604L。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/class.base.init.html`；cppreference `11.html` N1986（gcc 4.7 / clang 3.0）。

# N1791 — Extended friend declarations（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `3ae7bb93c9bd`，输出 `41 41`）。

## 为什么引入（[why]）
C++98 用 `friend class X` 必须带 elaborated 关键字且类须先声明；C++11 [class.friend] 允许 simple-type-specifier 作为 friend，并允许 template 参数作 friend（`template<class T> friend class X;`）。

## 用例
- `case.cpp`：`friend class B;`（B 未先声明）、`template<class T> friend class X;`（X 从未定义，仅声明），B::peek 与 X<int>::touch 访问私有成员；输出 `41 41`。
- 外围探针三方一致：`friend int get(A);`（函数）、`friend class Box<int>;`（特化）、`typedef` 名作 friend。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 3ae7bb93c9bd。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/class.friend.html`；cppreference `11.html` N1791（gcc 4.7 / clang 2.9）。

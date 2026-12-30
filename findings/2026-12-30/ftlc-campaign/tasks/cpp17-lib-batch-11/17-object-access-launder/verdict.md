# 17-object-access-launder — 支持

**Feature**: std::launder (Object access)
**Paper**: P0137R1 (CWG 1776: replacement of class objects containing reference members; launder)

## 为什么引入（why）
引入动机：placement-new 替换含 const/引用成员的完整对象后，编译器可能复用旧指针/常量值；std::launder 给出指向新对象的最优地址指针（[ptr.launder]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/launder.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/ptr.launder.html

## 穿透性用例
case.cpp：const int 成员对象析构后原位重构造、launder 读新值、const X* 形式、平凡对象地址保持、noexcept 与返回类型断言。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 9cc73cae1775 相同。（另注：C++17 的 launder 是 constexpr，但本次未把 constexpr 求值用例纳入最小集。）

**Verdict: 支持**

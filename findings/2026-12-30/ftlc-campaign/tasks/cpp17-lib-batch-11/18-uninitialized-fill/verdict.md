# 18-uninitialized-fill — 支持

**Feature**: std::uninitialized_fill
**Paper**: P0040R3 (Extending memory management tools)

## 为什么引入（why）
引入动机：算法级未初始化内存填充，C++17 起允许对非平凡类型用 std::addressof + placement new（LWG 2433），并保证异常安全（[uninitialized.fill]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/uninitialized_fill.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/uninitialized.fill.html

## 穿透性用例
case.cpp：int 数组 4 元素填充、部分范围重填、类类型 Track 在 raw storage 构造并计数 alive、destroy 对称析构、Bomb 第 3 次拷贝抛异常时已构造对象全部析构（dtor=3）、空范围 no-op、uninitialized_fill_n 返回末尾迭代器。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 154e15144b7b 相同。

**Verdict: 支持**

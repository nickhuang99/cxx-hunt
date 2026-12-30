# 07-owner-less — 支持

**Feature**: std::owner_less<void> (transparent owner_less)
**Paper**: P0074R0 (Transparent std::owner_less)

## 为什么引入（why）
引入动机：让 std::owner_less 成为透明比较器（is_transparent），对 shared_ptr/weak_ptr 混合类型、mixed ptr 的 map/set 无需统一 shared_ptr<T> 类型。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/owner_less_void.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/util.smartptr.ownerless.html

## 穿透性用例（case.cpp）
case.cpp：is_transparent 检测、owner_less<> == owner_less<void>、shared_ptr×shared_ptr / shared_ptr×weak_ptr / weak_ptr×shared_ptr / weak_ptr×weak_ptr 四向比较、aliasing shared_ptr 同控制块判定、std::set<shared_ptr<int>, owner_less<>> 去重到 2、空 weak_ptr 比较。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 2d4ad65e80ef 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

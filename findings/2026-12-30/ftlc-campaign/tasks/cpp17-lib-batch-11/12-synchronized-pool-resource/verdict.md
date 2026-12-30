# 12-synchronized-pool-resource — 支持

**Feature**: synchronized_pool_resource (构造集/类型特征)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：覆盖 synchronized_pool_resource 的全部构造形式与非拷贝/虚基特征、do_is_equal 恒等、pool 复用（[mem.res.pool.ctor]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/synchronized_pool_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.ctor.html

## 穿透性用例（case.cpp）
case.cpp：非拷贝/非拷贝赋值/派生断言、default/upstream 指针/opts/opts+upstream 四构造、is_equal 自反与非同类 0、经 memory_resource* 多态调用、64 次 64B 分配的 upstream 次数 < 64（池化生效）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 88b5b97e6e27 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

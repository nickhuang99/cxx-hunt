# 13-unsynchronized-pool-resource — 支持

**Feature**: unsynchronized_pool_resource (类型/生命周期/嵌套容器)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：测非线程安全池的析构归还（即使未 deallocate）、与 pmr::vector 增长、0 字节与 64 对齐分配、is_equal（[mem.res.pool.overview]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/unsynchronized_pool_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.overview.html

## 穿透性用例（case.cpp）
case.cpp：100 次未释放分配后析构不崩、pmr::vector<int> 500 元素增长、allocate(0) 非空、allocate(16,64) 对齐、is_equal。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 2afb87c75b80 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

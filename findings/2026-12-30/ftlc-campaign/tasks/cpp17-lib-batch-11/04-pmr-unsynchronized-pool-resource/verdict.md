# 04-pmr-unsynchronized-pool-resource — 支持

**Feature**: std::pmr::unsynchronized_pool_resource
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：非线程安全的池化 resource（单线程更快），语义同 synchronized 版，无内部锁。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/unsynchronized_pool_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.overview.html ；mem.res.pool.mem.html

## 穿透性用例（case.cpp）
case.cpp：upstream_resource 指针回读、32 块 24B 分配对齐、释放再分配不新增 chunk、超阈值 (4096B) 直通 upstream 且 32 对齐、release() 释放、四种构造函数形态。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 d969a970369f 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

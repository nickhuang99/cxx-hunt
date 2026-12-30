# 10-null-memory-resource — 支持

**Feature**: null_memory_resource (as default resource)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：把 null_memory_resource 设为默认资源可强制检测“不该分配”的路径，也是 02 页的互补面（[mem.res.global]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/null_memory_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.global.html

## 穿透性用例（case.cpp）
case.cpp：set_default_resource(null) 后默认 pmr::vector<int> push_back 抛 bad_alloc、显式 polymorphic_allocator(null).allocate 抛、恢复后默认构造 polymorphic_allocator 指向恢复后的 default。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 2ffa589a64d5 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

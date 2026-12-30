# 02-pmr-null-memory-resource — 支持

**Feature**: std::pmr::null_memory_resource
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：提供一个“任何分配都抛 bad_alloc”的 memory_resource，用于栈上缓冲的 monotonic_buffer_resource 上游，保证不会偷偷去堆分配（cppreference 例子）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/null_memory_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.global.html

## 穿透性用例（case.cpp）
case.cpp：单例、sz=0/1/16/4096 全部抛 bad_alloc、deallocate 是 no-op、is_equal 恒等、与 monotonic_buffer_resource(buf, n, null) 搭配：缓冲够时在缓冲内、溢出时抛 bad_alloc。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0，md5 cde6b8024e4b 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

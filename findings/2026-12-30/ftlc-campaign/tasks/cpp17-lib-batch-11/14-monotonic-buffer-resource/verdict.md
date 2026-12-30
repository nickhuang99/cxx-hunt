# 14-monotonic-buffer-resource — 支持

**Feature**: monotonic_buffer_resource (全构造集/单调性/release)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：覆盖 monotonic_buffer_resource 的 4 种构造、单调递增分配、release() 后复用、null 上游溢出、is_equal 恒等（[mem.res.monotonic.buffer]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/monotonic_buffer_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.monotonic.buffer.ctor.html ；mem.res.monotonic.buffer.mem.html

## 穿透性用例（case.cpp）
case.cpp：4 构造 + 用户 buffer 构造、upstream_resource() 回读、初始 buffer 内分配指针单调递增、release() 后可再分配、default 上游即 default resource、null 上游 + 32B 初始缓冲溢出抛 bad_alloc 且 release 后 32B 仍可分配、is_equal 恒等。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 62734dbf97cc 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

# 05-pmr-monotonic-buffer-resource — 支持

**Feature**: std::pmr::monotonic_buffer_resource
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：只增不删（析构统一释放）的快速分配器，可用用户预置 buffer 免堆（[mem.res.monotonic.buffer]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/monotonic_buffer_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.monotonic.buffer.general.html ；mem.res.monotonic.buffer.mem.html

## 穿透性用例（case.cpp）
case.cpp：64B 初始缓冲吸收两次 16B 分配、超出则向上游取 chunk 且 16 对齐、release() 归还、release 后仍可用、局部 buffer + null upstream 全在栈内且溢出抛 bad_alloc、默认构造可用。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 6320e40b4e3a 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

# 03-pmr-synchronized-pool-resource — 支持

**Feature**: std::pmr::synchronized_pool_resource
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：线程安全的池化 memory_resource；按块大小分池、按块向 upstream 补货、释放后复用块、release() 归还全部内存（[mem.res.pool.overview]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/synchronized_pool_resource.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.overview.html ；mem.res.pool.mem.html

## 穿透性用例（case.cpp）
case.cpp：计数 upstream —— 分配 16 块、释放、再分配不产生新 chunk（复用）；options() 的 max_blocks_per_chunk>0 且 largest_required_pool_block>=请求值（[mem.res.pool.mem]/3 允许值不同）；超阈值请求直通 upstream；release() 归还原 chunk；默认构造可用。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 a809514fbdf6 相同。（ftlc 实际返回 max_blocks_per_chunk=8 vs gcc/clang=4，实现自由，[mem.res.pool.mem]/3 允许，不构成 DIFF。）

**Verdict: 支持** — 三方编译/运行/输出完全一致。

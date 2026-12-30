# 11-pool-options — 支持

**Feature**: pool_options (语义面)
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：测 pool_options 的文档语义——0 值被实现默认取代、显式值被尊重、max_blocks_per_chunk 限制每次上游 chunk 的块数、largest_required_pool_block 截断（[mem.res.pool.options]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/pool_options.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.options.html

## 穿透性用例（case.cpp）
case.cpp：{0,0} 初始化的 pool 回报非零默认值、{2,1024} 被回报 >=1024（且 max_blocks_per_chunk <=2）、{2,1024} 分配 16x16B 使上游分配 >=8 次（chunk 含至多 2 块）、{4,64} 时 65B 分配直通 upstream。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 271c80aedd7b 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

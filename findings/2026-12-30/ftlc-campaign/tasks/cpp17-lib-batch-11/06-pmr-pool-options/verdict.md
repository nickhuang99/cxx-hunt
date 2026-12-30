# 06-pmr-pool-options — 支持

**Feature**: std::pmr::pool_options
**Paper**: P0220R1 (Polymorphic memory resources)

## 为什么引入（why）
引入动机：池资源的构造选项集合 (max_blocks_per_chunk / largest_required_pool_block)，便于调优（[mem.res.pool.options]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/pool_options.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/mem.res.pool.options.html

## 穿透性用例（case.cpp）
case.cpp：成员类型为 std::size_t、聚合/可平凡拷贝断言、值初始化为 0、聚合初始化 {4,256}、赋值/拷贝、传给 unsynchronized_pool_resource 后 options() 回报非零且 >= 请求阈值。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 10d6cb5327d2 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。

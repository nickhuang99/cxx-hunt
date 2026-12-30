# 14-scoped-allocator-adaptor — DIFF

**Feature**: std::scoped_allocator_adaptor
**Paper / std**: P0433R2 (CTAD) / [allocator.adaptor] C++17

## 为什么引入（why）
把有状态分配器传播进嵌套容器（vector of vector<string>）——适配器的核心用途（uses-allocator 构造）。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | **1** | gcc/clang 输出 `nested size=1 inner=2 / str=abc size=3 / ok`；ftlc CC=1 `no matching function for call to '__ftl_range_assign(std::string, std::string, const std::scoped_allocator_adaptor<std::allocator<std::string>>)'` |
| probe_ctad.cpp | 1 | 1 | 0 | libstdc++ 16.2.0 头无 CTAD 指南（host 头缺口，note）；ftlc 接受（符合 P0433R2，正确） |

**Verdict: DIFF** — case 的嵌套 vector<vector<int>>/vector<string> emplace 路径 ftlc 编译失败（repro_min.cpp），gcc/clang 通过 → DIFF，查重命中 known #1390（同一 `__ftl_range_assign` + scoped_allocator_adaptor 错误族），不重报；probe_ctad 是 libstdc++16 头缺口（三方里只有 ftlc 对，不记 DIFF）。

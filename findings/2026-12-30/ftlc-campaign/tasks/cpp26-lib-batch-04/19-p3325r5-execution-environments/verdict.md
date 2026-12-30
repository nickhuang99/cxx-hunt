# 19-p3325r5-execution-environments — 判定: ftlc-unsupported

**特性**：P3325R5 A utility for creating execution environments（C++26）
**为什么引入**：`std::execution::env` / `prop` / `query` 组合查询式执行环境（as_awaitable 等）。
**规范 / 文档**：cppreference local: en/cpp/execution.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/exec.env.html（`template<queryable... Envs> struct env;`）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`std::execution::env{ std::execution::prop{ std::execution::get_allocator, 1 } }` + `query(e, get_allocator)`。**gcc 16.2.0 cc=1（`'env' is not a member of 'std::execution'`）、clang23 cc=1、clangctl cc=1、ftlc cc=1（`use of undeclared identifier 'env'`）**——三方都未实现（libstdc++16 的 <execution> 只有并行策略；ftlc 的 std::execution 在 mdspan_flat.hpp 里只有 seq/par/par_unseq）。
- **判定依据**：三方都拒且三家都未实现该特性（不是 ftlc 独有缺陷，与 batch-03 p2300r10 同类）→ **ftlc-unsupported（无 issue）**。

**判定：ftlc-unsupported**

# 18-p1928r15-simd — 判定: ftlc-unsupported

**特性**：P1928R15 <simd> data-parallel types（C++26）
**为什么引入**：std::simd / std::simd::vec 数据并行类型（取代 experimental 的 <experimental/simd>）。
**规范 / 文档**：cppreference local: en/cpp/header/simd.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/simd.*.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`#include <simd>`；`std::simd::vec<int,4>` iota + `v + 1`。**gcc cc=0 run 输出 `4 4`（md5 b1454e9eb1d2567365d78729e19e9f1f）**（gcc16 以 `std::simd::vec` TEMP 名实现）。
- **ftlc cc=1**：`error: 'simd' file not found`（无此 header）。
- **已有 issue**：GitHub #937 OPEN「C++26: the `<simd>` header is missing」（user 已报，ftlc 0.5.3 时即缺，0.5.5 仍缺）。**known #937, no new issue**（不重开）。
- **判定依据**：gcc 接受运行，ftlc 拒 → 归 ftlc-unsupported（缺头，已知 #937）。

**判定：ftlc-unsupported**

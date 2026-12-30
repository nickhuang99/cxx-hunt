# 09-p3138r5-cache-latest-view — 判定: DIFF

**特性**：P3138R5 std::ranges::cache_latest_view（C++26）
**为什么引入**：cache_latest_view / views::cache_latest 把 range 的「最新一个值」缓存在 non-propagating-cache；配合 non-propagating-cache 使用（P3138R5）。
**规范 / 文档**：cppreference local: en/cpp/ranges.html / range.cache.latest.view；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/range.cache.latest.view.html、version.syn.html（`__cpp_lib_ranges_cache_latest` 202411L）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`std::views::cache_latest(v)` 求和 + distance + `range<view>` 静态断言。**gcc 16.2.0 cc=0 run 输出 `6 3`（md5 ff967f0745732b7fff718721c9c629d4）**；clangctl(gcc16 headers) cc=0 同 md5。
- **ftlc 0.5.5 cc=1**：`error: use of undeclared identifier 'views'`（连 `std::views` 都不存在——ftlc ranges.hpp 只有 `__views_iota` 等内部名，无 `namespace views`）；clang23+libstdc++11 cc=1（`no member named 'cache_latest' in namespace 'std::ranges::views'`，旧 header）。
- **FTM**：`__cpp_lib_ranges_cache_latest` ftlc 未定义、gcc 202411L（#701 家族）。
- **判定依据**：gcc 接受运行、ftlc 拒绝（缺 views::cache_latest）→ DIFF 候选（GitHub `cache_latest` total=0）。

**判定：DIFF**

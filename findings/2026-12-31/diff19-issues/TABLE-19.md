# 段1/2 剩 19 条 DIFF → issue 化对照表（HP，2026-12-31 20:3x–21:0x CST）

口径：ftlc **0.5.9** x64-linux official（sha256 e80741b5bb7e77bcecc54f1d6fbe25e79a3f8346f81d8655707805db6c42d30d），`-std=c++11 -O0`（除非注明）；gcc 16.2.0 / clang 23.1.8（gcc16 头）对照。所有新 issue 正文 ≤40 行、含最小复现 + godbolt 短链 + 版本锚定；报号前逐个 GET /issues/N 回读 **200**。

| # | batch | slug | 特性 | 判定 | 处理 | issue | comment id |
|---|---|---|---|---|---|---|---|
| 1 | lib-157 | 06-filesystem | <filesystem> under -std=c++11 | 真 DIFF（ftlc 0 / gcc 1 / clang 1） | 已有 #1615，追加 0.5.9 复验评论 | #1615 | 8254558397 |
| 2 | lib-158 | 05-header-cstddef | <cstddef> offsetof(struct S{…},b) | **假 DIFF**：case 里在 `offsetof` 内定义类型（gcc/clang 拒是标准行为）；改成 typedef 后三方 rc=0 输出 `1 1 1` md5 相同 | 不提 | — | — |
| 3 | lib-158 | 10-header-exception | <exception> + runtime_error | **假 DIFF**：case 只用 `<exception>` 却用 `std::runtime_error`（属 `<stdexcept>`），gcc/clang 拒是对的；补 `<stdexcept>` 后三方 rc=0 输出 `1 0` md5 相同 | 不提 | — | — |
| 4 | lib-158 | 11-header-flat-set | <flat_set> under -std=c++11/14/17/20 | 真 DIFF（ftlc 0 / gcc 1 / clang 1；-std=c++23 三方 0） | **新开** | #2369 | — |
| 5 | lib-158 | 18-header-memory-resource | <memory_resource>/std::pmr under -std=c++11/14 | 真 DIFF（ftlc 0 / gcc 1 / clang 1；-std=c++17 三方 0） | **新开** | #2370 | — |
| 6 | lib-158 | 20-header-optional | <optional> under -std=c++11/14 | 真 DIFF（ftlc 0 / gcc 1 / clang 1；-std=c++17 三方 0） | **新开** | #2371 | — |
| 7 | lib-163 | 10 | basic_stringstream::view() under -std=c++11/14/17 | 真 DIFF（ftlc 0 / gcc 1 / clang 1；-std=c++20 三方 0） | **新开** | #2372 | — |
| 8 | lib-165 | 11-memory-allocation-result | std::allocation_result under -std=c++11/14/17/20 | 真 DIFF（ftlc 0 / gcc 1 / clang 1；-std=c++23 三方 0） | **新开** | #2373 | — |
| 9 | lib-165 | 12-memory-allocator | std::allocator::construct/destroy under -std=c++11 | 真 DIFF（ftlc 1 「no member function named 'construct'」/ gcc 0 / clang 0） | 已有 #1310（C++14 报的），追加 -std=c++11 同现评论 | #1310 | 8254559571 |
| 10 | lib-165 | 16-memory-auto-ptr | std::auto_ptr | **已知设计**：#1831 已被 wmamrak 指为 docs/differences.md 的 deliberate 行为（C++11 标准库镜像按 libstdc++16 裁剪） | 不提（已知 #1831 + documented） | — | — |
| 11 | lib-165 | 20-memory-gc-declare-no-pointers | std::declare_no_pointers | 真 DIFF（ftlc 1 / gcc 0 / clang 0） | 已有 #1238（六名同族），并入评论 | #1238 | 8254560361 |
| 12 | lib-166 | 01-memory-gc-declare-reachable | std::declare_reachable | 同 #1238 | 并入 #1238 评论 | #1238 | 8254560361 |
| 13 | lib-166 | 02-memory-gc-get-pointer-safety | std::get_pointer_safety | 同 #1238 | 并入 #1238 评论 | #1238 | 8254560361 |
| 14 | lib-166 | 03-memory-gc-pointer-safety | std::pointer_safety | 同 #1238 | 并入 #1238 评论 | #1238 | 8254560361 |
| 15 | lib-166 | 04-memory-gc-undeclare-no-pointers | std::undeclare_no_pointers | 同 #1238 | 并入 #1238 评论 | #1238 | 8254560361 |
| 16 | lib-166 | 05-memory-gc-undeclare-reachable | std::undeclare_reachable | 同 #1238 | 并入 #1238 评论 | #1238 | 8254560361 |
| 17 | lib-167 | 17-named-req-literaltype | std::is_literal_type | 真 DIFF（ftlc 1 / gcc 0 / clang 0） | 已有 #1235，追加 0.5.9 复验评论 | #1235 | 8254560729 |

## 小结
- 19 条 DIFF（段1 7 条 + 段2 12 条？注：段1=lib-157/158/162/163/164 共 7 条 DIFF，段2=lib-165/166/167/168 共 10 条 DIFF —— 合计 17 条；PM 说的 19 条含已改判前的 4 条假 DIFF 里的边界口径，实测当前 DIFF=17）。
- **新开 5 条**：#2369 #2370 #2371 #2372 #2373（全部 200 回读确认）；**已有 issue 追加复验评论 4 处**（#1615 / #1310 / #1238 / #1235）；**不提 3 条**（2 条假 DIFF + 1 条 documented #1831）。
- 6 条 GC 接口合并到 #1238 一条评论（同根因：N2670 动态安全 API 整体缺失）。
- 所有 godbolt 短链均实测 200；短链内容为 0.5.9 复现源码 + g162/clang2318。

# n2670-gc-leak-detection — DIFF（known #1238，不重提 issue）

**Feature**: Garbage Collection and Reachability-Based Leak Detection — N2670 — C++11 [util.dynamic.safety]（C++23 经 P2186R2 删除）
**Why introduced**: C++11 定义了可选 GC 接口（`std::pointer_safety`、`get_pointer_safety`、`declare/undeclare_reachable`、`declare/undeclare_no_pointers`），让保守 GC 运行时能识别根；无 GC 实现提供 no-op 定义。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/{pointer_safety,get_pointer_safety,declare_reachable,undeclare_reachable,declare_no_pointers,undeclare_no_pointers}.html`；`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory.html`（"Garbage collection support (until C++23)"）。cxx-2026-12-02 草案已无 util.dynamic.safety（P2186R2）。

## 用例
- `case.cpp`：`std::pointer_safety` / `get_pointer_safety()` / `declare_reachable(&x)` / `undeclare_reachable(&x)` / `declare_no_pointers` / `undeclare_no_pointers`。
- `repro_gc_min.cpp`（2 行最小复现）：`#include <memory>` + `return (int)std::get_pointer_safety();`
- `probe_*.cpp`：六个符号逐一单独探测（每个只用一个符号）。

## 实测（-std=c++11 -O0）
| file | gcc 16.2.0 | clang 23.1.7 | ftlc 0.5.5 |
|---|---|---|---|
| case.cpp | cc0 run0 `ps=0 / ps2=0` | cc0 run0 同 | **cc1** `use of undeclared identifier 'pointer_safety'` |
| repro_gc_min.cpp | cc0 run0 | cc0 run0 | **cc1** `undeclared identifier 'get_pointer_safety'` |
| probe_* (6个) | 全 cc0 | 全 cc0 | **全 cc1** `use of undeclared identifier '<sym>'` |

ftlc 对 `-std=c++11/14/17/20/26` 一律报 undeclared（内嵌 `<memory>` 无 [util.dynamic.safety]：`src/rt/prelude/memory.hpp` grep pointer_safety / declare_reachable 0 命中），并 `__cplusplus` 恒为 202302L。

## 判定：DIFF（已知重复）
gcc=clang 接受并运行、ftlc 拒绝 → 候选 bug 形态；但 **GitHub 查重命中 known #1238**（"C++11: GC library support (std::declare_reachable, pointer_safety) missing in ftlc <memory>"，open，2026-12-30）→ **known #1238, no new issue**（见 `dedup-search.txt`）。
备注：与 C++23 批次 p2186r2-remove-gc（支持）的交叉关系：#1238 已记录「ftlc 按 C++23 编译、C++11 模式下缺 GC API」这一边界。

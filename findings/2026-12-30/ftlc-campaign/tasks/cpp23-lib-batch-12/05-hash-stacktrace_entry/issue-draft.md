# issue-draft — C++23: std::hash<std::stacktrace_entry> has no specialization (rejects-valid)

**状态：候选 DIFF（HP 复核后再提）** · feature: std::hash<std::stacktrace_entry> (P0881R7) · ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8

## 最小复现 `repro_min.cpp`

```cpp
#include <stacktrace>
#include <functional>
int main() {
    std::hash<std::stacktrace_entry> h;
    std::stacktrace_entry e{};
    return (int)(h(e) == h(e)) - 1;
}
```

## 实测结果

| 编译器 | compile rc | run rc |
|---|---|---|
| gcc 16.2.0 | 0 | 0 |
| clang 23.1.7 | 0 | 0 |
| ftlc 0.5.5 | 1 | — |

ftlc 错误：`error: std::hash has no specialization for 'std::stacktrace_entry'`（case.cpp:14，repro_min.cpp:5）。
完整 case.cpp：gcc/clang cc=0 run=0 输出 `has_default=1 eq_hash=1 set_dedup=1 cur_ok=1`（md5 98b7129688727bfdd155ea8188eb16a1）。

## 规范依据

- ISO N4950 `[stacktrace.hash]`（18.6.5.1）：该头必须提供 `template<> struct hash<std::stacktrace_entry>` 特化，`operator()` 为 `noexcept`。
- 本地 cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/stacktrace_entry/hash.html`

## 源码定位（ftlc 源码树 /tmp/rysana-os-ftlc-04df8fc）

`src/rt/prelude/locale.hpp:1005-1051` 定义了 `stacktrace_entry` 与 `basic_stacktrace`，但 prelude 中没有 `hash<stacktrace_entry>` 特化（`unordered.hpp` 只有主模板 + 2-3 处其它类型的特化）。与前一批 #1239（<stacktrace> 空壳，已提）是不同缺陷：本条是 hash 特化缺失，与 #1239 不重叠。

## GitHub 查重记录（repo:rysana-os/ftlc，2026-12-30）

| 关键词 | total_count | 命中 |
|---|---|---|
| `stacktrace_entry` | 1 | #1251（P2693R1 format stacktrace，无关）、#1239（stacktrace 空壳，无 hash 特化） |
| `std::hash+stacktrace_entry` | 0 | — |
| `stacktrace+hash` | 1 | #701（仅 FTM 宏缺失） |
| `hash+specialization` | 6 | #1342（chrono hash）、#1146、#1051、#404、#91、#262、#129 — 都不是 stacktrace |

结论：无已报 issue 覆盖 `hash<std::stacktrace_entry>` 特化缺失；#701 仅涵盖 `__cpp_lib_stacktrace` FTM 宏。

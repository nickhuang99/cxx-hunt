# issue-draft — C++23: std::hash<std::basic_stacktrace<A>> has no specialization (rejects-valid)

**状态：候选 DIFF（HP 复核后再提）** · feature: std::hash<std::basic_stacktrace> (P0881R7) · ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8

## 最小复现 `repro_min.cpp`

```cpp
#include <stacktrace>
#include <functional>
int main() {
    std::hash<std::stacktrace> h;
    std::stacktrace st;
    return (int)(h(st) == h(st)) - 1;
}
```

## 实测结果

| 编译器 | compile rc | run rc |
|---|---|---|
| gcc 16.2.0 | 0 | 0 |
| clang 23.1.7 | 0 | 0 |
| ftlc 0.5.5 | 1 | — |

ftlc 错误：`error: std::hash has no specialization for 'std::basic_stacktrace<std::allocator<std::stacktrace_entry>>'`（case.cpp:15）。
完整 case.cpp：gcc/clang cc=0 run=0 输出 `default_ctor=1 eq_hash=1 dedup=1 cur_ok=1`（md5 7e5fd068444e7ad32661bfed6bbdfeb9）。

## 规范依据

- ISO N4950 `[stacktrace.hash]`（18.6.5.1）：`template<class Allocator> struct hash<basic_stacktrace<Allocator>>;` 且 `operator()` 为 noexcept。
- 本地 cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/hash.html`

## 源码定位

`src/rt/prelude/locale.hpp:1050` 定义了 `using stacktrace = basic_stacktrace<allocator<stacktrace_entry>>;`，但 `unordered.hpp:70` 只有通用 `hash` 主模板（对无特化类型报 "std::hash has no specialization"），缺 basic_stacktrace 特化。

## GitHub 查重记录（repo:rysana-os/ftlc，2026-12-30）

| 关键词 | total_count | 命中 |
|---|---|---|
| `basic_stacktrace` | 2 | #1251、#1239（stacktrace 空壳） |
| `stacktrace+hash` | 1 | #701（FTM 宏） |
| `stacktrace+hash+specialization` | 0 | — |
| `std::hash` | 16 | #1342（chrono hash）、#1146、#1051、#404、#701、#91、#262、#129 — 无 stacktrace |

结论：无已报 issue 覆盖 `hash<basic_stacktrace<Allocator>>` 特化缺失（与 #1239 空壳、#701 宏无关）。

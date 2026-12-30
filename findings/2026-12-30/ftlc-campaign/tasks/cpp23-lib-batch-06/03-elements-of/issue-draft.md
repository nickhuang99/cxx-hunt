# Issue draft — std::ranges::elements_of is not a nameable type in ftlc (`use of undeclared identifier 'ranges'`)

**状态**：草稿（HP 复核后才提）。**查重**：见 `dedup-search.txt`（GitHub rysana-os/ftlc：`elements_of` 3 条 #790/#821/#701，无本条；`does not name a type ranges` 9 条无命中）→ 不是重复。

**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）对照。`-std=c++23 -O0`，`FTLC_NOCACHE=1`。
**类别**：标准库——缺少 `std::ranges::elements_of` 这个名字（P1206R7 / [range.elementsof]，C++23）。

## Summary
`std::ranges::elements_of<R, Allocator>` is a standard class template in `<ranges>` (C++23, [range.elementsof] 26.5.6).
ftlc has the type internally in the prelude as `__ranges_elements_of` (`src/rt/prelude/coroutine.hpp:330`),
which powers the contextual rewrite `co_yield std::ranges::elements_of(r);` inside `std::generator`
(see `probe_generator_elements_of.cpp` — that spelling works in all three compilers), but naming the type
directly as `std::ranges::elements_of<T>` is rejected.

## Minimal repro (`min/repro_elements_of_min.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  std::ranges::elements_of<std::vector<int>&> e{v};
  std::printf("%zu\n", e.range.size());
  return 0;
}
```

## Actual vs expected
| compiler | compile rc | run | message |
|---|---|---|---|
| gcc 16.2.0 | 0 | `3` | — |
| clang 23.1.7 | 0 | `3` | — |
| **ftlc 0.5.5** | **1** | — | `min/repro_elements_of_min.cpp:7:3: error: use of undeclared identifier 'ranges'` |

Other forms hitting the same gap:
- `template <class R> void take(std::ranges::elements_of<R>);` → `error: expected a type` (only with `<generator>` included; without it `use of undeclared identifier 'ranges'`),
- `auto e = std::ranges::elements_of{v};` (CTAD) → same error,
- `auto e = std::ranges::elements_of<decltype(v)&>{v};` → same error.

## Standard reference
- cppreference local mirror: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_of.html`
- ISO draft: `/mnt/sda3/diabloforum/cxx-2026-12-02/` (`range.elementsof`), P1206R7.
- Members: `range` (type R) and `allocator` (default `std::allocator<std::byte>`), both `[[no_unique_address]]`; deduction guide `elements_of(R&&, A = A()) -> elements_of<R&&, A>`.

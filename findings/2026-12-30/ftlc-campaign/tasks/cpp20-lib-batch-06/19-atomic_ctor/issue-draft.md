# issue-draft — `static_assert(ai.load() == 0)` silently skipped by ftlc (only a warning) — KNOWN FAMILY

**Status**: NOT a new issue. Same root-cause family as open **#410** / **#888** / **#925** / **#926** / **#1223**
(ftlc skips evaluating a non-constant `static_assert` condition with only `-Wstatic-assert-unchecked`).
Same exact repro was already filed from batch-04 `17-p0883r2-constexpr-atomic-default-ctor`
(HP-ACCEPTANCE: same family #410, not re-filed).

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8. **Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Repro (`repro_min.cpp`)
```cpp
#include <atomic>
constexpr std::atomic<int> ai{};
static_assert(ai.load() == 0);   // std::atomic::load is NOT constexpr in C++20
int main(){}
```

| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `error: non-constant condition for static assertion` / `call to non-'constexpr' function ...load` |
| clang 23.1.7 | 1 | `error: static assertion expression is not an integral constant expression` |
| **ftlc 0.5.5** | **0** | `warning: static assertion not checked: FTLC cannot evaluate 'ai.load() == 0' [-Wstatic-assert-unchecked]` |

## Standard reference
- [atomics.types.operations] — `std::atomic<T>::load` is not `constexpr` in C++20 (constexpr since C++26, P3309).
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/load.html`.
- Positive parts (P0883R2: `constexpr std::atomic<int> ai{};` compiles, value-init `a.load()==0`, `atomic_flag` default clear)
  are three-way identical (md5 b4e7219ed73e231446cd4e298edbdff0).

## Dedup
`dedup-search.txt` — 5 queries; family already tracked (#410/#888/#925/#926/#1223); batch-04 reported the same
atomic case. **No new issue** — record only.

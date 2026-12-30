# C++20: `weak_ordering` conversions — partial->weak is KNOWN #1295; int/bool conversions are NEW (see 05)

**Status**: known **#1295** (`std::weak_ordering w = std::partial_ordering::less;` accepted) — no new issue for that case. The `int -> ordering` / `ordering -> bool` conversions reproduced here are the same new root cause as `05-strong_ordering/issue-draft.md`; fold them into that single issue.

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
int main() {
  std::weak_ordering w = std::partial_ordering::less;   // known #1295
  std::weak_ordering w2 = 5;                            // NEW (05 family)
  bool b = w; (void)b;                                  // NEW (05 family)
  (void)w2; return 0;
}
```

| compiler | compile rc |
|---|---|
| gcc 16.2.0 | 1 (`no viable conversion from 'const partial_ordering' to 'std::weak_ordering'`) |
| clang 23.1.7 | 1 |
| **ftlc 0.5.5** | **0** |

## Standard basis

- ISO C++20 [cmp.categories]: only strong->weak, strong->partial, weak->partial conversions exist; no partial->weak, no int<->category, no category->bool.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/weak_ordering.html`.

# Issue draft — NO NEW ISSUE (DIFF is the known #888/#410 family: static_assert over a constexpr initializer_list is "not checked")

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0`
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts with a warning)
- **Feature**: 06-constexpr-initializer-list-utility-tuple — constexpr for <initializer_list>, <utility> and <tuple> (N3471)

## Summary

A `static_assert` whose condition reads a `constexpr std::initializer_list` through its iterators is
not evaluated by ftlc; it emits `-Wstatic-assert-unchecked`, exits 0 and links a binary, while
gcc/clang reject the (false) assertion at compile time.

Minimal repro `min_static_assert_initializer_list_iter.cpp`:

```cpp
#include <initializer_list>
constexpr std::initializer_list<int> il = {1, 2, 3};
static_assert(il.begin() + 1 == il.end() - 1, "should be FALSE: 1 != 2");
int main() { return 0; }
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`static assertion failed: should be FALSE: 1 != 2`) | not_run |
| clang 23.1.7 | 1 (`static assertion failed due to requirement 'il.begin() + 1 == il.end() - 1'`) | not_run |
| ftlc 0.5.5 | **0** — `warning: static assertion not checked: FTLC cannot evaluate 'il.begin() + 1 == il.end() - 1' [-Wstatic-assert-unchecked]` | run rc=0 |

The same warning fires on `case.cpp`'s two TRUE initializer_list static_asserts
(`il.size() == 3`, `*il.begin() == 1 && *(il.end() - 1) == 3`) — they pass only because nothing is
checked. The runtime values are identical on all three (`il.end()-il.begin() == 3`,
`il.begin()+1 != il.end()-1`), so the defect is diagnostic only, but it accepts a false program.

## Classification

This is the same root cause as **known #888** (an unevaluable `static_assert` becomes a warning,
open) and **#410** (errors inside `static_assert` condition ignored, open); `-Wstatic-assert-unchecked`
is the documented behaviour of `src/support/diag.h:77` StaticAssertUnchecked.
No new issue filed; recorded against #888/#410. See `dedup-search.txt`.

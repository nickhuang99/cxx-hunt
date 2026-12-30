# Issue draft — NO NEW ISSUE (DIFF is known #410, static_assert condition with a missing member type is not diagnosed)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0` (same at c++17/c++20/c++23)
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 03-result-of-sfinae — std::result_of and SFINAE (N3462)

## Summary

`static_assert(std::is_same<NoType::type, int>::value, "x")` where `NoType` has no member `type`:
gcc and clang reject the program (`'type' is not a member of 'NoType'`), ftlc compiles it with
exit code 0 and no diagnostic at all. The same expression outside a `static_assert`
(`bool b = std::is_same<NoType::type, int>::value;`) is rejected by ALL THREE compilers, so the
gap is the `static_assert` condition path only.

Minimal repro `min_static_assert_missing_type.cpp`:

```cpp
#include <type_traits>
struct NoType {};
static_assert(std::is_same<NoType::type, int>::value, "x");
int main() { return 0; }
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`'type' is not a member of 'NoType'`) | not_run |
| clang 23.1.7 | 1 (`no member named 'type' in 'NoType'`) | not_run |
| ftlc 0.5.5 | **0** (no diagnostic, no warning even with `-Wall`) | run rc=0, empty |

Same behaviour when the missing type is reached through `std::result_of<F(Incomplete&)>::type`
(`probe_result_of_incomplete_in_static_assert.cpp`): ftlc cc=0, gcc=clang cc=1
(`'type' is not a member of 'std::result_of<F(Incomplete&)>'`).

## Root cause (matches the existing report)

`Parser::static_assertion()` (`src/front/parse_decls.cpp:2350-2382`, snapshot 04df8fc49ed8) parses
the condition inside `softly(...)`, which drops errors; and the fallback parse with errors enabled
only runs when `sure_fail_` is set. A missing-member error is swallowed and the assertion is not
checked (no `-Wstatic-assert-unchecked` warning either when cond is null).

This is the same mechanism as **known issue #410** ("Some errors in a `static_assert` condition are
ignored, so a false `static_assert` can pass", open), in the same family as #888 / #925 / #1223.

## Dedup

See `dedup-search.txt`: `static assertion not checked` -> #410/#888/#925/#1223/#926;
`static_assert missing member` -> no new hit; `result_of incomplete` / `N3462` -> total 0.
Conclusion: known #410, no new issue filed. Recorded here for the campaign ledger only.

# Issue draft — ftlc accepts `std::common_iterator<I, I>` despite the `!same_as<I,S>` constraint

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

cppreference `cpp/iterator/common_iterator` declares
`template< std::input_or_output_iterator I, std::sentinel_for<I> S > requires ( !std::same_as<I, S> && std::copyable<I> ) class common_iterator;`
([iter.common.iterator]). gcc 16.2.0 and clang 23.1.7 reject `std::common_iterator<int*, int*>` at the constraint
(template constraint failure / constraints not satisfied). ftlc accepts the type alias (cc=0); only constructing it
from `int*` fails later as "call to common_iterator<int*,int*> is ambiguous" — the `!same_as<I,S>` constraint is not
enforced at class-template instantiation. ftlc source: `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/type_traits.hpp:1392-1393`
has `requires(input_or_output_iterator<It> && sentinel_for<S, It> && !is_same_v<It, S> && copyable<It>)` — the
constraint text is present, so this looks like constraint checking being skipped when the class is only used in
an alias / sizeof context (same family as the non-dependent requires acceptance).

## Minimal repro (`min_common_iterator_same.cpp`)

```cpp
#include <iterator>
int main(){
  using CI = std::common_iterator<int*, int*>;
  (void)sizeof(CI*);
  return 0;
}
```

## Actual vs expected

| compiler | cc | diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | template constraint failure for `class std::common_iterator` |
| clang 23.1.7 | 1 | constraints not satisfied for class template `common_iterator` [with _It = int*, _Sent = int*] |
| **ftlc 0.5.5** | **0** | (none) |

## Standard reference

cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/common_iterator.html`; ISO C++20
[iter.common.iterator] (Constraints: `!same_as<I, S> && copyable<I>`).

## Dedup

`dedup-search-common-iterator.txt`: 0 matching issues.

# issue-draft — std::reverse_iterator<NotIter> accepted for a non-iterator type (KNOWN #421 family, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++14 -O0`

## DIFF probe
`min_reverse_iterator_not_iter.cpp`:
```cpp
#include <iterator>
struct NotIter {};
int main() { std::reverse_iterator<NotIter> r; (void)r; return 0; }
```
gcc 16.2.0 / clang 23.1.7 cc=1 (`no type named 'iterator_category' in 'std::iterator_traits<NotIter>'` — [reverse.iterator]
requires an iterator over which iterator_traits is defined); ftlc 0.5.5 cc=0. Same for
`min_make_reverse_iterator_not_iter.cpp` (make_reverse_iterator(NotIter{})).
Dereferencing `*r` is diagnosed by ftlc (`cannot convert 'void' to 'int'`).
ftlc definition: src/rt/prelude/type_traits.hpp:1081-1100 (uses `iter_value_t`/`__ftl_rit_ref`, no iterator_traits
requirement).

## Status
Known **#421** (open, "Lazy parsing of templates inherently accepts invalid code") family. **No new issue.**
(case.cpp positive behaviour agrees three-way, md5 3d4f8da0c0eea19d8d6f9ac7b0481eb6.)

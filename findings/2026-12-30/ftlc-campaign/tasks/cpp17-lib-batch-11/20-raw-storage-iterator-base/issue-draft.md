# issue-draft — C++17: std::raw_storage_iterator (and raw_storage_iterator::base()) missing from <memory>

## status
NEW — candidate, no duplicate found (see dedup-search.txt). Family: missing-library-entities
(#1235 is_literal_type, #1357 is_sufficiently_aligned).

## Version
- ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
- source snapshot HEAD 04df8fc49ed8 (`/tmp/rysana-os-ftlc-04df8fc`) — `grep -rn raw_storage_iterator src/` → 0 hits
- gcc 16.2.0, clang 23.1.7 (libstdc++ 11), `-std=c++17 -O0` on all three

## Standard basis
cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw_storage_iterator.html`:
`template<class OutputIt, class T> class raw_storage_iterator;` — in `<memory>` since C++98,
**deprecated in C++17**, **removed in C++20**. So under `-std=c++17` (this batch's standard) it
must still exist, and `raw_storage_iterator::base()` is "(since C++17)" per
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw_storage_iterator/base.html`
(ISO [depr.memory.raw.storage] / [depr.raw.storage.iterator]).

## Minimal repro (probe_raw_storage_min.cpp)
```cpp
#include <memory>
int main(){
  int buf[1];
  std::raw_storage_iterator<int*, int> it(buf);
  *it = 5;
  return it.base() == buf ? 0 : 1;
}
```

## three-way result (-std=c++17 -O0)
| compiler | cc | run | note |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | warning: 'std::raw_storage_iterator' is deprecated [-Wdeprecated-declarations] |
| clang 23.1.7 | 0 | 0 | same |
| **ftlc 0.5.5** | **1** | n/a | `error: use of undeclared identifier 'raw_storage_iterator'` |

case.cpp (construct, base()==buf, write + ++, base()==buf+1, read back the two elements):
gcc/clang cc=0 run=0 stdout `base_before=1\nbase_after=1 vals=5 6\n` (md5 c5c846ec9ffb);
ftlc cc=1 `error: use of undeclared identifier 'raw_storage_iterator'`.

## Expected
`#include <memory>` under `-std=c++17` provides `std::raw_storage_iterator<OutputIt, T>` with
`base()`, `operator=`, `operator*`, `operator++`. The type is deprecated in C++17 — a deprecation
warning (or none) is fine, but rejecting the identifier is not.

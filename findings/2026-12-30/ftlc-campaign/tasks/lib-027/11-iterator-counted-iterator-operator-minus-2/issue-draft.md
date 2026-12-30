# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: a `constexpr` `std::counted_iterator` object's `count()`/`base()`/`*`/`operator-` are rejected as "not a constant expression"

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Page**: cppreference `en/cpp/iterator/counted_iterator/operator-2` (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted_iterator/operator-2.html`)

## Minimal repro

```cpp
#include <cstdio>
#include <initializer_list>
#include <iterator>
int main(){ static constexpr auto v = {1,2,3,4,5,6};
  constexpr std::counted_iterator<std::initializer_list<int>::const_iterator> it{v.begin(), 4};
  constexpr auto d1 = it - std::default_sentinel; constexpr auto d2 = std::default_sentinel - it;
  static_assert(d1 == -4 && d2 == 4);
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=ee2db16e864e out='d1=-4 d2=4\n'
run clang rc=0 md5=ee2db16e864e out='d1=-4 d2=4\n'
ftlc  cc=1 err="case.cpp:6:18: error: constexpr variable 'd1' must be initialized by a constant expression ... note: evaluation stopped: read of 'it', whose value is not known at compile time (declared at case.cpp:5) (inside 'operator-(const counted_iterator<int~k*>&, default_sentinel_t&)')"
```

Additional probes (all /tmp, same flags):
- `constexpr auto c = it.count();`  -> ftlc cc=1 (same "read of 'it' ... not known at compile time"), gcc cc=0
- `constexpr auto b = it.base();`   -> ftlc cc=1, gcc cc=0
- `constexpr auto x = *it;`         -> ftlc cc=1, gcc cc=0
- `static_assert(it.count() == 3);` -> ftlc cc=1 "non-constant condition for static assertion", gcc cc=0
- A user-defined `struct W { int n; constexpr int count() const { return n; } };` with `constexpr W w{3}; constexpr auto c = w.count();` -> ftlc cc=0 (so the defect is specific to the library `counted_iterator` object, not to constexpr member calls generally)

## Why

`std::counted_iterator`'s `constexpr` member functions (`count()`, `base()`, `operator*`, and the `std::default_sentinel` `operator-` overloads of [counted.iter.nonmember]) are declared `constexpr` in C++20; the cppreference `operator-2` page's own Example uses `constexpr` objects and `static_assert` (the case above is the page's example shape with a `printf` added). ftlc compiles/validates other constexpr objects fine, but reading the `counted_iterator`'s state inside its constexpr members reports the object as "not known at compile time".

## Dedup

dedup-search.txt -> 0 matching issues for this root cause (checked live GitHub search API on repo:rysana-os/ftlc and the 1274-issue local snapshot).

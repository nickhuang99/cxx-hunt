# Issue draft (candidate — HP must reproduce before filing)

**Title**: `std::generator<T>::promise_type::operator new(size_t)` is missing for the default `Allocator=void` (C++23 P2502R2)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0` (see cmd.txt)

## Minimal repro
```cpp
// P2502R2 [coroutine.generator] promise_type::operator new overload (1):
//   void* operator new(size_t size) requires same_as<Allocator,void> || default_initializable<Allocator>;
// std::generator<int> has Allocator = void  =>  the overload must be present.
// ftlc coroutine.hpp:441 writes  requires(!is_void_v<Al> && is_default_constructible_v<Al>)
// which EXCLUDES the default Allocator=void case -> gcc/clang accept, ftlc rejects.
#include <generator>
#include <cstddef>
#include <cstdio>
int main(){
  using P = std::generator<int>::promise_type;
  void* p = P::operator new(static_cast<std::size_t>(64));
  std::printf("%d\n", (int)(p != nullptr));
  P::operator delete(p, static_cast<std::size_t>(64));
}
```

## Observed
gcc 16.2.0: cc=0, output `1\n`; clang 23.1.7: cc=0, output `1\n`;
ftlc 0.5.5: cc=1 `error: no matching function for call to 'operator new(unsigned long)'`

```
# repro_min.cp — three-way re-run (-std=c++23 -O0)
gcc_cc=0 run_rc=0 md5=b026324c6904 out='1\n'
clang_cc=0 run_rc=0 md5=b026324c6904 out='1\n'
ftlc_cc=1 err='/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/06-generator-promise-type-operator-new/repro_min.cpp:11:13: error: no matching function for ca'
```

## Why
ISO [coroutine.generator] / cppreference `cpp/coroutine/generator/promise_type/operator_new.html` declares
overload (1) `void* operator new(std::size_t size) requires std::same_as<Allocator, void> || std::default_initializable<Allocator>`.
For the default `std::generator<int>` (Allocator = void) the overload must be enabled.
ftlc `src/rt/prelude/coroutine.hpp:441` writes
`static void* operator new(size_t n) requires(!is_void_v<Al> && is_default_constructible_v<Al>)`
— the condition is inverted: it EXCLUDES `Al = void` and uses `is_default_constructible_v` instead of
`default_initializable` (and drops `same_as<Allocator,void>`). So the standard requires it present and ftlc hides it.
Caveat (measured): a requires-probe shows `has_new1 0 1` (ftlc vs gcc/clang 1 1) for Allocator=void and 1 1 for
Allocator=std::allocator<std::byte>. Coroutine creation itself works (`for (int v : gen())` in case.cpp fails only at
the explicit `P::operator new(64)` line).

## Dedup
dedup-search.txt -> no duplicate found (only #790 yield_value allocator and #701 FTM). HP re-check before filing.

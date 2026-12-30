# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++23: std::out_ptr_t accepts a pointer type without a release() member (std::out_ptr_t<int*&, int*> is accepted)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: -std=c++26 -O0

## Minimal repro (repro_min_accept.cpp)
```cpp
#include <memory>
#include <cstdio>
int main(){ int* raw = nullptr;
  std::out_ptr_t<int*&, int*> op(raw);
  (void)op; printf("ok\n"); }
```
## Observed
- gcc 16.2.0: cc=1 `bits/out_ptr.h:459:25: error: static assertion failed` (the adapted pointer must support `release()` / smart pointer protocol)
- clang 23.1.7 (gcc16 headers): cc=1 `bits/out_ptr.h:109:19: error: reference to type 'int *' requires an initializer`
- ftlc 0.5.5: cc=0 run=0 `ok` (accepts; `out_ptr_t` only stores the pointer and has no Mandates check)
## Why
[out.ptr.t] mandates `Pointer` supports `std::pointer_traits<Pointer>::rebind` / deleter protocol (the adapted source must be a smart pointer with `release()`); ftlc does not constrain `out_ptr_t<Smart, Pointer>`.
## Dedup
dedup-search.txt -> no duplicate (only #701 FTM umbrella).

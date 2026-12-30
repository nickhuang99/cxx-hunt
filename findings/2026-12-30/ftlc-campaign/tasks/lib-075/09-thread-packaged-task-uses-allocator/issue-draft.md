# issue-draft — NEW candidate: C++11: std::uses_allocator<std::packaged_task<R>, Alloc> is false under -std=c++11 (specialization missing; true_type until C++17)

**Title**: C++11: std::uses_allocator<std::packaged_task<R>, Alloc> is false under -std=c++11 (specialization missing; true_type until C++17)

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `thread/packaged task/uses allocator`. std::uses_allocator<std::packaged_task<R>, Alloc> is false in -std=c++11 (should be true_type until C++17)

### Minimal repro (`repro_min.cpp`)
```cpp
// std::uses_allocator<std::packaged_task<R>, Alloc> is true_type since C++11 (removed in C++17,
// P0591R4? no: cppreference "since C++11 (removed in C++17)"); gcc/clang report t=1, ftlc t=0.
#include <future>
#include <memory>
#include <cstdio>
int main() {
    std::printf("t=%d\n", (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value);
    return 0;
}
```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 't=1\n' |
| clang 23.1.7 (gcc 16 headers) | 0 | 0 | 't=1\n' |
| **ftlc 0.5.5** | 0 | 0 | 't=0\n' |
| ftlc stderr[0] | - | | |

### Standard reference
- C++11 [futures.task] / cppreference thread/packaged_task/uses_allocator: specialization : true_type, since C++11 (removed in C++17)
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/packaged_task/uses_allocator.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
uses_allocator -> 2 (#1361 flat_* containers, #1390 scoped_allocator_adaptor string; unrelated); packaged_task uses_allocator -> 0; uses_allocator promise -> 1 (#1361). 0 hits.

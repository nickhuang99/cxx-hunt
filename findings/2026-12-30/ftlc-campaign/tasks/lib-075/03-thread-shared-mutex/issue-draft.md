# issue-draft — NEW candidate: C++11: C++17 std::shared_mutex and std::scoped_lock are accepted under -std=c++11 (version gate missing)

**Title**: C++11: C++17 std::shared_mutex and std::scoped_lock are accepted under -std=c++11 (version gate missing)

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `thread/shared mutex`. C++17 std::shared_mutex accepted under -std=c++11

### Minimal repro (`repro_min.cpp`)
```cpp
// <shared_mutex> / std::shared_mutex is C++17 (P0152R1); under -std=c++11 gcc/clang reject, ftlc accepts
#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    m.lock(); m.unlock();
    std::printf("ok\n");
    return 0;
}
```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | '' |
| clang 23.1.7 (gcc 16 headers) | 1 | None | '' |
| **ftlc 0.5.5** | 0 | 0 | 'ok\n' |
| ftlc stderr[0] | - | | |

### Standard reference
- P0152R1 (<shared_mutex>, C++17); cppreference thread/shared_mutex (since C++17)
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_mutex.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
shared_mutex -> 1 hit (#701 FTM macros, unrelated); shared_mutex C++11 -> 0; shared_mutex accepts -> 0; version gate c++11 -> 3 (#1494 C++11 accepts C++20/C++17 unordered_set members — related family, different feature). New candidate.

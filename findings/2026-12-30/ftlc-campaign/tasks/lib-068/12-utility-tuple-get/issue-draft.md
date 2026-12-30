# issue-draft — NEW candidate: C++11: C++14 std::get<T>(tuple) / std::get<T>(pair) are accepted under -std=c++11

**Title**: C++11: C++14 std::get<T>(tuple) / std::get<T>(pair) are accepted under -std=c++11

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `utility/tuple/get`. C++14 std::get<T>(tuple) accepted under -std=c++11

### Minimal repro (`repro_min.cpp`)
```cpp
// std::get<T>(tuple) is C++14 (N3421); under -std=c++11 gcc/clang reject, ftlc accepts
#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, double> t(1, 2.5);
    double d = std::get<double>(t);
    std::printf("%.1f\n", d);
    return 0;
}
```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | '' |
| clang 23.1.7 (gcc 16 headers) | 1 | None | '' |
| **ftlc 0.5.5** | 0 | 0 | '2.5\n' |
| ftlc stderr[0] | - | | |

### Standard reference
- N3421 (C++14 std::get<T>); cppreference utility/tuple/get (overload (2) since C++14)
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/get.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
get<T> -> 200+ noisy hits (none about get by type); "get by type tuple" -> 4 (#1085/#1273/#1265/#701 none matches); tuple get type -> none. 0 hits for the C++14 get<T> leak.

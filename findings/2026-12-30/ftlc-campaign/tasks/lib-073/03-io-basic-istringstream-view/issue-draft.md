# issue-draft — NEW candidate: C++11: C++17 std::string_view (and C++20 basic_istringstream::view) are accepted under -std=c++11 (version gate missing)

**Title**: C++11: C++17 std::string_view (and C++20 basic_istringstream::view) are accepted under -std=c++11 (version gate missing)

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)

### Summary
Page `io/basic istringstream/view`. C++17 std::string_view / view() accepted under -std=c++11

### Minimal repro (`repro_min.cpp`)
```cpp
// <string_view> / std::string_view is C++17 (P0254R2); under -std=c++11 gcc/clang reject, ftlc accepts
#include <string_view>
#include <cstdio>
int main() {
    std::string_view v("abc");
    std::printf("%zu\n", v.size());
    return 0;
}
```

### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | '' |
| clang 23.1.7 (gcc 16 headers) | 1 | None | '' |
| **ftlc 0.5.5** | 0 | 0 | '3\n' |
| ftlc stderr[0] | - | | |

### Standard reference
- P0254R2 (<string_view>, C++17); P0408R7 (basic_istringstream::view(), C++20); cppreference io/basic_istringstream/view (since C++20)
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_istringstream/view.html`; ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`.

### Dedup
string_view C++11 -> 1 (#66 -Winclude unused headers, unrelated); string_view -> 36 hits: #1371 (C++17 accepts C++20 string_view ctor family), #1233/#1329/#1365/#1373/#1494 are the C++17->newer leak family; none is "-std=c++11 accepts std::string_view". New candidate.

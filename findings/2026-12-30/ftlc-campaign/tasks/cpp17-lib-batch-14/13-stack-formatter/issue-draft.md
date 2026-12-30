# issue-draft — NEW candidate: `<format>` / `std::format` usable under -std=c++17

**Title**: C++17: `<format>` and `std::format` (C++20, P0645R10) are accepted under -std=c++17

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

### Summary
`<format>` and `std::format` are C++20 ([format], P0645R10). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject with `'format' is not a member of 'std'` (their libstdc++ headers hide <format> below C++20). ftlc accepts `std::format("{}", 42)` (cc=0, runs, prints `[42]`) under -std=c++17 — a missing version gate on the format header/namespace entities.

### Minimal repro
```cpp
#include <format>
#include <string>
int main() { std::string x = std::format("{}", 42); return (int)x.size(); }
```
### Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`'format' is not a member of 'std'`) | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no member named 'format' in namespace 'std'`) | n/a |
| **ftlc 0.5.5** | **0** | `[42]` for the printf form |

### Standard reference
- C++20 [format], P0645R10; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format.html`, `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/format.html`.

### Dedup
- `repo:rysana-os/ftlc %3Cformat%3E` -> 81 (none matches; closest #1400 = C++23 formatter<stack> missing, opposite direction; #66 = -Winclude warning, not acceptance); `std::format C++17` -> 0; `format in:title C++17` -> 1 (#66). No duplicate.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)

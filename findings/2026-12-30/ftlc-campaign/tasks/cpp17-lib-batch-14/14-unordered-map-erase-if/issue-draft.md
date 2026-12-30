# issue-draft — NEW candidate: C++20 `std::erase_if` for unordered_map/unordered_set accepted under -std=c++17

**Title**: C++17: C++20 homogeneous `std::erase_if(std::unordered_map/unordered_set&, Pred)` is accepted under -std=c++17

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

### Summary
P0458R2 (C++20) introduced the homogeneous container erasure function templates `std::erase_if(unordered_map&, Pred)` / `std::erase_if(unordered_set&, Pred)` returning the number of removed elements ([unord.erasure]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject (`'erase_if' is not a member of 'std'`). ftlc accepts and runs it (cc=0; `n=2 sz=1`).

### Minimal repro
```cpp
#include <unordered_map>
int main() { std::unordered_map<int, int> m{{1, 1}}; return (int)std::erase_if(m, [](const std::pair<const int, int>&) { return true; }); }
```
### Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`'erase_if' is not a member of 'std'; did you mean 'enable_if'?`) | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no member named 'erase_if' in namespace 'std'`) | n/a |
| **ftlc 0.5.5** | **0** | runs; probe prints `n=2 sz=1` |

### Standard reference
- C++20 [unord.erasure], P0458R2; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/erase_if.html`, `.../unordered_set/erase_if.html`.

### Dedup
- `repo:rysana-os/ftlc erase_if` -> 4 unrelated (#116/#33/#493/#375); `erase_if in:title` -> 0; `erase_if C++17` -> 0; `P0458R2` -> 1 (#1494, C++11 gate for contains/extract, not erase_if). No duplicate.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)

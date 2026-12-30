# issue-draft — NEW candidate: C++23 `unordered_map::insert_range` accepted under -std=c++17

**Title**: C++17: C++23 container `insert_range(R&&)` (P1206R7) is accepted under -std=c++17 (unordered_map)

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

### Summary
P1206R7 (C++23) adds `insert_range(R&&)` to the sequence/associative/unordered containers ([unord.map.modifiers]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject (`no member named 'insert_range'`). ftlc accepts `m.insert_range(v)` on `std::unordered_map<int,int>` (cc=0, runs, inserts 2 elements).

### Minimal repro
```cpp
#include <unordered_map>
#include <vector>
int main() { std::unordered_map<int, int> m; std::vector<std::pair<int, int>> v{{1, 1}, {2, 2}}; m.insert_range(v); return (int)m.size(); }
```
### Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`'class std::unordered_map<int, int>' has no member named 'insert_range'`) | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no member named 'insert_range'`) | n/a |
| **ftlc 0.5.5** | **0** | probe prints `sz=2` |

### Standard reference
- C++23 P1206R7 [unord.map.modifiers]; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/insert_range.html`.

### Dedup
- `repo:rysana-os/ftlc insert_range` -> 3 (#1379/#1378/#1376, all std::string); `insert_range C++17` -> 0; `P1206R7` -> 4 (#1413 from_range guides, #1379, #1366, #1376). No duplicate for unordered_map::insert_range under c++17.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)

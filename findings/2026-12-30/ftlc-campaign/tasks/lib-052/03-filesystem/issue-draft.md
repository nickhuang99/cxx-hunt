# issue-draft — NEW candidate: `<filesystem>` / `std::filesystem` accepted under -std=c++11

**Title**: C++11: `<filesystem>` / `std::filesystem` (C++17, P0218R1) is accepted under -std=c++11

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)
**Binary**: ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)

### Summary
`std::filesystem` is C++17 ([fs], P0218R1). Under `-std=c++11` gcc 16.2.0 and clang 23.1.7 reject `<filesystem>`
(`'std::filesystem' has not been declared` / `no member named 'filesystem' in namespace 'std'`). ftlc accepts
`std::filesystem::path` and runs it (cc=0, run=0, prints `b` from `path("/a/b").filename().string()`) — a missing
version gate on the filesystem header/namespace entities, same family as #1371/#1373 (which cover other features).

### Minimal repro
```cpp
#include <filesystem>
#include <iostream>
int main() { std::filesystem::path p("/a/b"); std::cout << p.filename().string() << "\n"; return 0; }
```
### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 (`'std::filesystem' has not been declared; did you mean 'std::system'?`) | n/a | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no member named 'filesystem' in namespace 'std'`) | n/a | n/a |
| **ftlc 0.5.5** | **0** | 0 | `b` |

### Standard reference
- C++17 [fs], P0218R1; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html`, `.../filesystem/path.html`.

### Dedup (GitHub search API, 2026-12-30, repo:rysana-os/ftlc is:issue)
- `filesystem` → 29 (top: #1364 filesystem_error noexcept, #817 last_write_time, #1136 char8_t path, #66 -Winclude header, #242 directory_iterator) — none about `<filesystem>` being accepted under -std=c++11.
- `"filesystem" C++11` → 3 (#66, #336, #242) none match.
- `"<filesystem>" in:title` → 16 none about version gate.
- `"std::filesystem" -std=c++11` → 2 (#336, #242) none match.
See dedup-search.txt.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++11)

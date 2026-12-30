# issue-draft · p2546r5-debugging — ftlc <debugging> header provides no symbols (std::is_debugger_present / breakpoint)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing symbols (P2546R5/P2810R4)

## Minimal repro (`min/min.cpp`)
```cpp
#include <debugging>
int main(){ return std::is_debugger_present() ? 0 : 1; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min.cpp -o out`

## Observed
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | — (needs -lstdc++exp for the replaceable definition) |
| clang 23.1.7 | 0 | 0 | 0 |
| ftlc 0.5.5 | 1 | — | `error: use of undeclared identifier 'is_debugger_present'` |

`#include <debugging>` itself is accepted by ftlc; the header is empty (no is_debugger_present / breakpoint /
breakpoint_if_debugging).

## Expected (standard basis)
ISO C++26 [debugging] (P2546R5, P2810R4): `<debugging>` declares
`bool is_debugger_present() noexcept;`, `void breakpoint() noexcept;`, `void breakpoint_if_debugging() noexcept;`.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/is_debugger_present.html`, `breakpoint.html`, `breakpoint_if_debugging.html`

## Dedup
GitHub search `repo:rysana-os/ftlc is_debugger_present` → 0; `debugging` → 2 unrelated (#969 debug info, #883 a64). No known issue.

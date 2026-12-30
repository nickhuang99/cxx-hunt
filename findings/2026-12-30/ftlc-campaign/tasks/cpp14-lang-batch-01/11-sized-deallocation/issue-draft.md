# issue draft · invalid class-specific operator delete signature accepted (second parameter `char`)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (also c++17/20/23)

**Minimal reproducer** (`min_operator_delete_char.cpp`):
```cpp
#include <cstddef>
struct Bad {
    static void operator delete(void* p, char) { (void)p; }
    static void* operator new(std::size_t n) { return ::operator new(n); }
};
int main() { Bad* b = new Bad; delete b; return 0; }
```
ftlc: cc=0, no diagnostic, run rc=0.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: both reject, cc=1.
- gcc: `error: no suitable 'operator delete' for 'Bad'`
- clang: `error: no suitable member 'operator delete' in 'Bad'`

**Got (ftlc 0.5.5)**: accepted. Note the declaration alone (`probe_decl_only.cpp` without the delete expression) is accepted by all three — the divergence is at the `delete` expression where gcc/clang require a usual class-specific deallocation function (`operator delete(void*)`, `operator delete(void*, std::size_t)` in C++14).

**Standard / cppreference citation**:
- ISO C++14 [class.free]/2: if the deallocation function's second parameter has type `std::size_t` it is the sized form; [basic.stc.dynamic.deallocation]/2 lists the allowed signatures (`void operator delete(void*)`, `void operator delete(void*, std::size_t)` and array forms); [expr.delete]/10 requires the selected deallocation function to be a usual deallocation function.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/delete.html` ("size-unaware class-specific deallocation function (without a parameter of type std::size_t) ... size-aware ...").

**Positive check**: `case.cpp` — class `Sized` with both sized operator delete forms; size passed = 12 (sizeof), array size = 44; all three identical (md5 cd8b83885557aa09ced526383241c5da); `__cpp_sized_deallocation=201309L` in all three.

**Dedup search** (GitHub API repo:rysana-os/ftlc + author:nickhuang99, 2026-12-30; see dedup-search.txt):
- `operator delete second parameter` → #347, #493, #1274, #701 (unrelated); `operator delete size_t` → #1057, #1098, #1190, #790, #1055, #441 (replacement operator new, valarray, generator); `operator delete char` → #1057, #1104, #493, #790, #577, #701; `author:nickhuang99 delete` → #1243, #1249, #1234, #1258, #1180, #1227 (unrelated).
- No duplicate.

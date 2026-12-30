# issue-draft · N2670 GC support — KNOWN #1238 (no new issue)

**Status: duplicate of open issue #1238** — "C++11: GC library support (std::declare_reachable, pointer_safety) missing in ftlc `<memory>`" (https://github.com/rysana-os/ftlc/issues/1238, open, created 2026-12-30T00:16:05Z).

Repro here (`repro_gc_min.cpp`):
```cpp
#include <memory>
int main(){ return (int)std::get_pointer_safety(); }
```
- gcc 16.2.0 / clang 23.1.7 (`-std=c++11 -O0`): cc=0, run=0
- ftlc 0.5.5 (`-std=c++11 -O0`): cc=1 `error: use of undeclared identifier 'get_pointer_safety'`

All six C++11 [util.dynamic.safety] names fail in ftlc (`probe_*.cpp`); gcc/clang accept all six.
Per dedup (see `dedup-search.txt`) this is already reported as #1238 → **no new issue to file**; evidence added here for the C++11 batch record.

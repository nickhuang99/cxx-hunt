# issue-draft — std::shared_mutex accepted under -std=c++14 (DOCUMENTED std-mode, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++14 -O0`

## DIFF probe
`neg_shared_mutex_cxx17.cpp`:
```cpp
#include <shared_mutex>
int main() { std::shared_mutex m; m.lock(); m.unlock(); return 0; }
```
gcc 16.2.0 / clang 23.1.7 cc=1 (`'shared_mutex' is not a member of 'std'` — the type is C++17,
[shared.mutex] / P0644); ftlc 0.5.5 cc=0, run=0.

## Status
docs/differences.md:33-35: "C++ is C++23 (__cplusplus is 202302); every -std=c++ value below c++26 compiles C++23."
Issue #16 closed as by design; same std-mode leak family as #1329/#1330/#1332/#1233. **No new issue.**
(case.cpp C++14 surface — shared_timed_mutex/shared_lock — agrees three-way, md5 26eeb7d4ad475679cf95bde68efe25ec.)

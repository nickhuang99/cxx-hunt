# issue draft · ftlc fails to diagnose use of a deleted destructor (ill-formed accepted) — found during P2573R2 (= delete("reason")) testing

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer** (`min_dtor_delete.cpp`, and the message-less form `min_dtor_delete_plain.cpp` gives the same result):
```cpp
struct S { ~S() = delete("S may not be destroyed on the stack"); };
int main() { S s; return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_dtor_delete.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**:
- gcc cc=1 `error: use of deleted function 'S::~S()'`; clang cc=1 `error: attempt to use a deleted function: S may not be destroyed on the stack`

**Got (ftlc 0.5.5)**: ftlc cc=0; the program builds and runs rc=0. Same with plain `~S() = delete;` (`min_dtor_delete_plain.cpp`) → the missing rule is "a deleted destructor is ill-formed to call" ([class.dtor]/[dcl.fct.def.delete]), not the P2573R2 message text. A deleted default ctor (`S() = delete("nope")`) IS diagnosed by ftlc (cc=1 `call to deleted default constructor of 'S': nope`), so only the destructor path is affected.

**Standard / cppreference citation**:
- ISO C++23/C++26 [dcl.fct.def.delete]/2: "A construct that designates a deleted function implicitly or explicitly, other than to declare it, is ill-formed"; [class.dtor] destructor call at end of object's lifetime.
- cppreference `language/destructor.html` / `language/classes` (deleted destructor).

**Dedup search** (`dedup-search.txt`, repo:rysana-os/ftlc, 2026-12-30): "deleted destructor" total=10 (nearest #1249 union defaulted dtor, unrelated); "delete reason message" total=18 (nearest #1243 repeated =delete, #1312 invalid operator delete signature — unrelated). Not a duplicate.

**Positive case**: the P2573R2 feature itself (case.cpp) compiles/runs identically on all three (md5 50a2fabfdd276f573ff97ace8b11c5f4).

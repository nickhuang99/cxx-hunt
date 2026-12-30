# issue draft · ftlc accepts delete-expression on a pointer to an incomplete type (P3144R2, ill-formed)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer** (`min_delete_incomplete.cpp`):
```cpp
struct S;
void del(S* p) { delete p; }
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_delete_incomplete.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**:
- gcc cc=1 `error: operator 'delete' used on incomplete type [-Wdelete-incomplete]`; clang cc=1 `error: cannot delete pointer to incomplete type 'S'`

**Got (ftlc 0.5.5)**: cc=0 and the program links/runs rc=0.

**Standard / cppreference citation**:
- ISO C++26 [expr.delete]/4: "If the object being deleted has incomplete class type at the point of deletion, the program is ill-formed." (P3144R2 made it ill-formed in all contexts; before it was UB).
- Local draft: `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.delete.html` §4; cppreference `language/expressions/delete.html`.

**Dedup search** (`dedup-search.txt`, 2026-12-30): "delete incomplete type" total=2 (#211 wrong-code C/C++, #701 version — unrelated); "incomplete type delete" total=3 (#875 sys/syscall.h, #211, #701 — unrelated). Not a duplicate.

**Positive case**: `neg_complete_ok.cpp` (complete type, delete valid) agrees on all 3 (md5 c4d0ed3518089dff7521dc392051c9e5).

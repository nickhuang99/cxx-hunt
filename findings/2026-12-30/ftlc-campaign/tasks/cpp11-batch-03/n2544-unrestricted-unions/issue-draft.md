# issue draft · N2544: defaulted destructor of a union with a non-trivial member is not deleted (ill-formed program accepted)

**Version**: ftlc 0.5.5 (x64-linux), binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (source HEAD 04df8fc49ed8)
**Host**: Linux 5.15.0-185-generic
**Standard**: C++11 [class.dtor]/5 (a defaulted destructor for a union-like class X is defined as deleted if X has a variant member with a non-trivial destructor); the local post-C++23 draft cxx-2026-12-02/class.dtor.html 7.2.1 says the same; [class.union]/4 Note 3.

**Minimal repro** (`repro_union_deleted_dtor.cpp`, 3 lines):
```cpp
#include <string>
union U { int i; std::string s; };
int main(){ U u; return u.i; }
```
Also reproduces with `U u = {1};` (`repro2_union_deleted_dtor_init.cpp`) and with an explicit ctor `U() : i(3) {}` (`e_uul_meminit.cpp`).

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++11 -O0`, also c++17/20/23):
- gcc: `error: use of deleted function 'U::~U()'` (cc=1)
- clang: `error: attempt to use a deleted function` (cc=1)

**Got** (ftlc 0.5.5, `-std=c++11 -O0`): **cc=0** (no diagnostic); the binary runs rc=3. Same under c++17/c++20/c++23.

**Contrast (all 3 agree, so the positive part of N2544 works)**:
- `case.cpp` (union with `std::string` + placement new + manual dtor) → all cc=0 run=0, md5 c14f4a9560cf74fe6b003b90f2a839dd
- `neg_default_ctor_deleted.cpp` (`union U { int i; std::string s; };` default ctor) → all cc=1 (ftlc: `call to deleted default constructor of 'U'`)

**Source hint**: `src/front/sema_classes.cpp:3710` marks a union dtor as `dtor_hidden` via `sd->dtor_hidden |= (sd->is_union || f.variant) && !trivially_destructible(f.ty)` but the destructor-call path has no implicit-deleted-dtor diagnostic (the "call to deleted default constructor" check lives at `parse_decls.cpp:7798` for ctor only).

**Dedup search** (GitHub API, repo:rysana-os/ftlc, 2026-12-30): see `dedup-search.txt`.
- `union "deleted destructor"` → 0; `"implicitly deleted" destructor union` → 0; `union "non-trivial"` → 0; `union string destructor` → 2 (#541 Apple-silicon technical report, #701 FTM `<version>`) unrelated; `destructor deleted union member` → 0.
- `union destructor deleted` → 0.
- No duplicate found.

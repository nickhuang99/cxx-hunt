# Issue draft (candidate bug — HP 须复现后才提)

**Title**: C++: structured binding to private data members outside the class is accepted (P0969R0 accessibility)

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 neg_private_from_outside.cpp -o out`
**Standard**: ISO C++20 [dcl.struct.bind]/4 case 3 — after P0969R0 the non-static data members must be "accessible in the context of the declaration"; a binding declared in `main` cannot name a private member (cppreference `language/structured_binding.html` DR P0969R0).
**Dedup**: GitHub search `repo:rysana-os/ftlc structured binding private` → 0; `repo:rysana-os/ftlc structured binding access` → 0; `repo:rysana-os/ftlc structured binding` (title) → only #327 (P1061 packs, unrelated). Own issues #1211-#1263: none.

## neg_private_from_outside.cpp (minimum)
```cpp
struct S { private: int priv = 1; public: int pub = 2; };
int main() { S s; auto& [x, y] = s; return x; }
```
**Expected** (gcc 16.2.0): `error: cannot decompose inaccessible member 'S::priv' of 'S'`
**Expected** (clang 23.1.7): `error: cannot bind private member 'priv' of 'S'`
**Got** (ftlc 0.5.5): compiles rc=0, runs (rc=1, the returned x value) — accepted.

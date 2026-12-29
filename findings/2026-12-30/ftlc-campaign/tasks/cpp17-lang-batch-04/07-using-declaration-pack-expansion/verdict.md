# 07-using-declaration-pack-expansion — DIFF

**Feature**: Pack expansions in using-declarations (FTM)* — P0195R2 — ISO C++17 [namespace.udecl] / [temp.variadic]
**Why introduced**: expose overloaded members of a variadic set of bases without recursion (`template <class... Ts> struct Overloader : Ts... { using Ts::operator()...; };`) and allow a comma-separated using-declarator-list (`using A::f, A::g;`).
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/using_declaration.html` ("Pack expansions in using-declarations make it possible to form a class that exposes overloaded members of variadic bases without recursion"; Overloader example; "A using-declaration with more than one using-declarator is equivalent to a corresponding sequence … (since C++17)"). FTM `__cpp_variadic_using=201611L` (all 3).

## Positive (case.cpp)
- cppreference Overloader: `using Ts::operator()...;` with two lambdas (int / double overloads) → `overloader 5 5`
- pack-expanded overloaded member set: `struct Gather : Bases... { using Bases::value...; };` with B1::value(int), B2::value(double), B3::value(const char*) → `gather 1 2 3`
- comma-separated `using Two::a, Two::b;` and separate `using Two::a, Two::b;` → `use_two 10 20`, `shadow 99 20`
- `using Ts::f...;` with a pack element that has f → `both 5`
All three: cc=0 run=0, SAME OUT md5 `7d5605a498ce453fa2c8e2935736fdaa`

## Negative — DIFF (pack element without the named member accepted)
`neg_missing_member.cpp` / `min_missing_member.cpp`:
```cpp
struct A { int f() { return 0; } };
struct B {};
template <class... Ts> struct Both : Ts... { using Ts::f...; };
int main() { Both<A, B> b; return 0; }
```
| compiler | cc | first diagnostic |
|---|---|---|
| gcc 16.2.0 | 1 | `error: 'f' has not been declared in 'struct B'` |
| clang 23.1.7 | 1 | `error: no member named 'f' in 'B'` |
| ftlc 0.5.5 | **0** | (no diagnostic; the `Both<A,B>` instantiation is accepted; running the negative's `return b.f()` variant gives run rc=1) |

Rule: the pack expansion `using Ts::f...;` expands to a using-declaration naming `B::f`, which does not exist → ill-formed ([namespace.udecl]/ [temp.variadic]/5.4). cppreference using_declaration.html: a using-declarator must name a member of a base class.

**Verdict: DIFF** — positive pack-expansion semantics (including the cppreference Overloader and comma using-declarator lists) match; a non-existent member in the pack expansion is accepted → candidate bug, see `issue-draft.md`.

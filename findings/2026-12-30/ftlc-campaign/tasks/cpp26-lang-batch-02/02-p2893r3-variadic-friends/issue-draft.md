# issue draft · ftlc: C++26 friend-type-specifier-list / friend pack mis-handled (valid `friend class A, B;` rejected; `friend Ts...;` grants nothing so non-friend reads private)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

## A. valid program rejected: comma friend-class list
**Minimal reproducer** (`min_friend_list.cpp`):
```cpp
class B {};
struct Y { friend class A, B; private: int x = 7; };
class A { public: int peek(Y& y) const { return y.x; } };
int main() { Y y; A a; return a.peek(y); }
```
- gcc 16.2.0 / clang 23.1.7: cc=0, run rc=7 (both A and B are friends, [dcl.friend]/5 `friend-type-specifier-list` since C++26).
- ftlc 0.5.5: cc=1 `error: 'x' is a private member of 'Y'` at `A::peek`.

## B. ill-formed accepted: `friend Ts...;` makes nobody a friend (a non-friend can read private members)
**Minimal reproducer** (`min_friend_pack_overgrant.cpp`):
```cpp
struct A {};
template<class... Ts> struct Y { friend Ts...; private: int x = 7; };
struct F { int get(Y<A>& y) const { return y.x; } };
int main() { Y<A> y; F f; return f.get(y); }
```
- gcc/clang: cc=1 `'x' is a private member of 'Y<A>'`.
- ftlc: cc=0, runs rc=7 (F is not a friend yet reads private `x`).
- Also `min_undeclared.cpp`: `struct Y { friend class A, B; ... }` with undeclared B: gcc/clang cc=1 (`'B' has not been declared`), ftlc cc=0.

**Standard / cppreference citation**:
- cppreference `language/friend.html` Syntax row 5: `friend friend-type-specifier-list ; (since C++26)`; "Each specifier in friend-type-specifier-list names a class if the specifier is not followed by an ellipsis, otherwise pack expansion applies." / "If a named type is not a class type, it is ignored in this friend declaration."
- cppreference `compiler_support/26.html` P2893R3 (gcc 15, clang 20); ISO draft `dcl.friend.html`.

**Dedup search** (`dedup-search.txt`, 2026-12-30): "variadic friend" total=0; "friend declaration list" total=3 (#1106/#874/#111 unrelated); "friend pack expansion" total=2 (#870/#701 unrelated); "friend class list C++26" total=7 (#48/#1272/#1106/#380/#52/#115/#867 — friend function lookup/inline, unrelated). Not a duplicate.

**Positive case**: `template<class... Ts> struct H { friend Ts...; private: int h; }; H<F1>` works on all 3 (case.cpp md5 93bd106024f81a965d274d87a548900b) — `friend Ts...` *does* grant friendship when the template argument IS the accessing class (F1 == T), but the check is not tied to the pack list for *other* classes and the comma list syntax is broken.

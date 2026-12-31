**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
A call through a **parenthesized** qualified-id naming an overloaded static member function of a class template picks the wrong arity: `(S<4>::f)(1, 2)` fails with `wrong number of arguments to 'S<unsigned int:4>::f'`, although a two-parameter `f(int, unsigned)` exists. Writing `S<4>::f(1, 2)` (no parentheses) works, and the same parenthesized call on a non-template class `(S::f)(1, 2)` works. gcc 16.2.0 and clang 22.1.8 accept.

### Minimal repro (4 lines)
```cpp
template<unsigned N> struct S {
  static void f(int);
  static void f(int, unsigned);
};
int main(){ (S<4>::f)(1, 2); return 0; }
```
- ftlc 0.5.10: rc=1 `error: wrong number of arguments to 'S<unsigned int:4>::f'` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 22.1.8: rc=0

### Variants (ftlc / gcc / clang)
| variant | ftlc | gcc | clang |
|---|---|---|---|
| `(S<4>::f)(1, 2)` | 1 | 0 | 0 |
| `S<4>::f(1, 2)` (no parens) | 0 | 0 | 0 |
| `(S<4>::f)(1)` (one arg) | 0 | 0 | 0 |
| non-template `(S::f)(1, 2)` | 0 | 0 | 0 |
| `template<unsigned M> void g(){ (S<M>::f)(1, 2); }` | 1 | 0 | 0 |

### Real-world hit
Boost.Pool 1.88 `boost/pool/pool_alloc.hpp:473` calls `(singleton_pool<fast_pool_allocator_tag, sizeof(T), UserAllocator, Mutex, NextSize, MaxSize>::free)(ptr, n)` — 6 template arguments, parenthesized to force the function-pointer interpretation. 5 Boost.Wave test files fail with `wrong number of arguments to 'boost::singleton_pool<...>::free'`.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"parenthesized" static member overload` → #1175 (s.*p in SFINAE), #2412 (constructor-inheriting using-declaration); `"wrong number of arguments" to` → #1976/#1311/#2210/#72 — none about a parenthesized qualified-id call of an overloaded static member function of a class template; `"singleton_pool"` → 0.

### Compiler Explorer
https://godbolt.org/z/o7PE8xcjW

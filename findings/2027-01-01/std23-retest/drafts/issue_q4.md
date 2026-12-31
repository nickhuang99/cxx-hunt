**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official)
**Flags**: `-std=c++23 -O0`

### Summary
Two declarations of the same function template whose return type is spelled once through an alias template (`promote_t<T>`) and once through `typename promote<T>::type` are treated by ftlc as two different function templates, so a call becomes ambiguous (`call to 'f' is ambiguous`). [temp.over.link]/2 makes them equivalent (same token sequence after name lookup for the template name; the return type expression is equivalent). gcc 16.2.0 and clang 23.1.8 accept the declaration pair and the call.

### Minimal repro (5 lines)
```cpp
template <class T> struct promote { typedef T type; };
template <class T> using promote_t = typename promote<T>::type;
template <class T> promote_t<T> f(T);
template <class T> typename promote<T>::type f(T);
int main(){ return (int)f(1.0); }
```
- ftlc 0.5.10: rc=1 `call to 'f' is ambiguous` (0.5.8/0.5.9 same)
- gcc 16.2.0: rc=0
- clang 23.1.8: rc=0

### Variants (ftlc / gcc / clang)
| variant | ftlc | gcc | clang |
|---|---|---|---|
| alias first, `typename` second | 1 | 0 | 0 |
| `typename` first, alias second | 1 | 0 | 0 |
| both spelled with the alias | 0 | 0 | 0 |
| both spelled with `typename` | 0 | 0 | 0 |
| declarations only, no call | 0 | 0 | 0 |

### Real-world hit
Boost.Math 1.88 declares `expint(unsigned n, T z, const Policy&)` twice (`boost/math/special_functions/math_fwd.hpp:996` with `tools::promote_args_t<T>` and `boost/math/special_functions/expint.hpp:41` with `typename tools::promote_args<T>::type`); with ftlc `boost::math::expint(2u, 1.0)` fails with `call to 'expint' is ambiguous`. It breaks `libs/math/test/test_instances/{float,double,ldouble}_test_instances_9.cpp`.

### Dedup (GitHub search, repo:rysana-os/ftlc is:issue, 2027-01-01)
- `"promote" ambiguous` → 0; `"alias template" "return type" ambiguous` → 0; `"expint" ambiguous` → 0; `"same function template"` → #2044/#636/#1869/#1736/#1184/#1783 — none about alias-template vs `typename promote<T>::type` equivalence of two declarations.

### Compiler Explorer
https://godbolt.org/z/8eochf8fv

**Version**: ftlc 0.5.8 / 0.5.9 / 0.5.10 (x64-linux official); GCC 16.2.0, Clang 22.1.8
**Flags**: `-std=c++23 -O0`

### Summary
Inside a partial specialization of a class template on a pointer-to-member type, an alias-declaration that composes `D` (a function type) with a parameter list — `using q = D(const T&);` — is rejected with `a function cannot return a function`, even though the alias is never used. gcc 16.2.0 and clang 22.1.8 accept the program. This is how Boost.CallableTraits 1.88 detects pointer-to-member functions (`boost/callable_traits/detail/pmd.hpp:33`, `using qualified_function_type = D(invoke_type);`).

### Minimal repro (6 lines)
```cpp
struct foo;
template<class T> struct A { static constexpr bool value = false; };
template<class D, class T> struct A<D T::*> {
  using q = D(const T&);
  static constexpr bool value = true;
};
static_assert(A<void(foo::*)()>::value);
```
- ftlc 0.5.10: rc=1 `error: a function cannot return a function` (0.5.8/0.5.9 identical)
- gcc 16.2.0: rc=0 · clang 22.1.8: rc=0

### Variants (`-std=c++23 -O0`)
| code | ftlc | gcc | clang |
|---|---|---|---|
| `A<D T::*>` with `using q = D(const T&);` and `static_assert(A<void(foo::*)()>::value);` | 1 | 0 | 0 |
| same but `using q = D;` | 0 | 0 | 0 |
| same but `using q = void(const T&);` | 0 | 0 | 0 |
| same but `A<int>` (primary `value=false`, specialization never instantiated) | 0 | 0 | 0 |

### Real-world hit
Boost.CallableTraits 1.88: `libs/callable_traits/test/class_of.cpp`, `qualified_class_of.cpp`, `apply_member_pointer_pmd.cpp` fail on this (3 tests, `__ftl` message at `pmd.hpp:33`).

### Compiler Explorer
https://godbolt.org/z/x5W7c48c6

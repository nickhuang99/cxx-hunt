**Version** (`ftlc --version`):

ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7

**Command:**

```
ftlc -std=c++23 -fsyntax-only a.cpp
```

(also full compile/link: `ftlc -std=c++23 a.cpp -o a.out`)

**Source** (as small as you can make it):

```cpp
#include <type_traits>
int f(double){ return 1; }
auto (*p)(double) -> int = nullptr;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);
int main(){ p = f; p(1.0); }
```

**Expected:**

Accepted — gcc 16.2 and clang 23.1.7 both accept this, and `decltype(p)` is `int (*)(double)`.

**Got:**

```
a.cpp:4:15: error: static assertion failed
  4 | static_assert(std::is_same_v<decltype(p), int(*)(double)>);
    |               ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ false
```

and with the call left in:

```
a.cpp:5:41: error: called object is not a function
```

`decltype(p)` is `std::nullptr_t` instead of `int (*)(double)` (checked at run time: `std::is_same_v<decltype(p), std::nullptr_t>` is 1 under ftlc, 0 under gcc/clang).

Notes / narrowing (all measured with ftlc 0.5.5, `-std=c++23 -fsyntax-only`):

| form | gcc 16.2 | clang 23.1.7 | ftlc 0.5.5 |
|---|---|---|---|
| `auto (*p)(double) -> int = nullptr;` | 0 | 0 | **1** (`is_same_v` false / ptrfn=0 nullptr_t=1) |
| `auto (*p)() -> int = nullptr;` | 0 | 0 | **1** |
| `auto (*p)(double) -> int = 0;` | 0 | 0 | **1** (`unable to deduce 'int (*)(double)' from 'int'`) |
| `auto (*p)(double) -> int = &f;` | 0 | 0 | 0 (fine) |
| `auto (*p)(double) -> int;` (no initializer) | 0 | 0 | 0 (fine) |
| `int (*p)(double) = nullptr;` | 0 | 0 | 0 (fine) |
| `auto p = nullptr;` | 0 | 0 | 0 (`std::nullptr_t`, correct) |
| `auto (*p)(double) -> int (*)[3] = nullptr;` | 0 | 0 | **1** (`decltype(p)` is `std::nullptr_t`) |

So: a variable declared `auto (*p)(args) -> R` with a trailing return type, initialized with `nullptr`
(or `0`), appears to have its type deduced from the initializer (like `auto p = nullptr` → `nullptr_t`)
rather than from the declared function-pointer type. With `=&f` or no initializer it is correct.
The same happens for the more elaborate `auto (*var2)(double) -> int (*)[3] = nullptr;` from the
cppreference `declaration` page example (`int (*(*var1)(double))[3]` vs `auto (*var2)(double) -> int (*)[3]`)
which is where I hit it.

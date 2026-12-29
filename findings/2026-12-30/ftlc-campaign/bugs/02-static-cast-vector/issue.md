**Version** (`ftlc --version`):

ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (master 04df8fc)

**Command:**

```
ftlc -std=c++23 -O0 min.cpp -o a.out
```

**Source** (as small as you can make it):

```cpp
#include <vector>
int main(){ auto v = static_cast<std::vector<int>>(10); return (int)v.size() == 10 ? 0 : 1; }
```

**Expected:**

Compiles and exits 0. `std::vector<int>` has a converting (explicit) constructor from `size_type` (C++11 [container.requirements]), and `static_cast<T>(expr)` with a class type `T` performs direct-initialization ([expr.static.cast]/4, [dcl.init]/17.6.1: "if the initializer is a parenthesized expression-list, the object is direct-initialized"). gcc 16.2.0 and clang 23.1.7 both accept and print size 10.

**Got:**

```
min.cpp:2:52: error: cannot convert 'int' to 'std::vector<int>'
  2 | int main(){ auto v = static_cast<std::vector<int>>(10); return (int)v.size() == 10 ? 0 : 1; }
    |                                                    ^^
```

**Narrowing the bug**

- `std::vector<int> v(10);` compiles fine (direct-init works).
- `std::vector<int> v = static_cast<std::vector<int>>(std::vector<int>(10));` compiles (cast from same type works).
- `struct S { explicit S(int) {} }; S s = static_cast<S>(1);` compiles (user-defined class converting ctor works).
- `static_cast<std::string>(5)` also fails with `cannot convert 'int' to 'std::string'`.
- So: `static_cast<LibraryClass>(int)` does not consider the explicit converting constructor, while the same shape with a user class does.

**Root cause + patch (2026-12-30, HP)**

`src/front/parse_exprs.cpp` `finish_named_cast()`: the `static_cast` to a `std::vector` branch only fires when
the operand is a class:

```cpp
if (name == "static_cast" && cxx() && ty->is_vector() && v->ty->is_class()) { ... vector_init ... }
```

`ty->is_class()` is `kind==Struct && !std_vector && !std_string` (ast.h:374), so for `std::vector`.
With `v` = `int`, the cast falls through to `cast_full()` and dies at
`if (!e->ty->is_scalar() || !to->is_scalar()) cannot_convert(...)` (sema_arith_ext.cpp:1216).

Patch (1 line): drop the `v->ty->is_class()` guard (vector_init itself rejects bad arguments).
Verified: `static_cast<std::vector<int>>(10)` rc 0, runs, `size()==10`; 51 train programs old/new rc identical (diffs=0).

**Version** (`ftlc --version`):

ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (master 04df8fc)

**Command:**

```
ftlc -std=c++23 -O0 min.cpp -o a.out && ./a.out
```

**Source** (as small as you can make it):

```cpp
#include <cstdio>
struct A {};
template<class T> void f(T) { std::puts("#1"); }
template<class T> void g(T* t) { (f)(t); }      // point of reference of f (two-phase lookup)
template<class T> void f(T*) { std::puts("#2"); }
int main(){ A* p = nullptr; g(p); }
```

**Expected:**

Prints `#1` and exits 0. For an unqualified dependent call `(f)(t)` (parenthesized => ordinary lookup only, no ADL), the candidate set is fixed at the point of definition ([temp.res]/12 + [temp.point]), i.e. template `f(T)` only. `f(T*)`, declared after `g`'s definition, is not considered. gcc 16.2.0 and clang 23.1.7 both print `#1`.

**Got:**

FTLC compiles and prints `#2` — it considers templates declared after the point of definition / instantiation.

**This affects real cases; three variants (all tested, all gcc=clang=expected, all ftlc wrong):**

1. `bugs/03-two-phase-lookup/function_template-36.cpp` (cppreference [temp.point] example for function templates):
   - gcc/clang print `#1`, ftlc prints `#2`.
2. `function_template-40.cpp` (same + explicit specialization after POR):
   - gcc/clang print `#1`, ftlc prints `#3`.
3. `function_template-44.cpp` (unqualified `f(t)` without parentheses; #2 added via ADL; #3 explicitly specializes #1 per [temp.expl.spec]):
   - gcc/clang print `#2`, ftlc prints `#3`.

So the issue is not only "ADL vs ordinary lookup"; the two-phase candidate freeze point is not respected and explicit specialization attribution goes wrong too.

**gcc/clang commands (same option set for both):**

```
g++ -std=c++23 -O0 min.cpp -o a.out && ./a.out     # #1
clang++ -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 min.cpp -o a.out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ && ./a.out   # #1
```

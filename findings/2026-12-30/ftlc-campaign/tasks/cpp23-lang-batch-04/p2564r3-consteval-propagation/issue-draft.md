# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++23: P2564R3 consteval propagation not implemented — address of an escalated immediate function and runtime calls are accepted`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++23 -O0 repro_addr_immediate.cpp -o out` (and `repro_runtime_call.cpp`)
**Standard**: ISO C++23 [expr.const] / [dcl.constexpr] (P2564R3, DR against C++20), `__cpp_consteval` 202211L; cppreference `language/consteval.html`, `feature_test.html`.
**Dedup**: GitHub search `repo:rysana-os/ftlc P2564` → **#701 open** (`<version>: 43 feature-test macros are not defined and 15 have an older value`, body lists `__cpp_consteval 201811 → 202211 immediate-escalating functions (P2564)`); `repo:rysana-os/ftlc consteval` → #360 closed (consteval call not constant expression accepted inside constexpr function). This behavior report (accepting &f<int> and runtime call of escalated f<int>) is NOT the macro issue; it is the semantic part.

## repro_addr_immediate.cpp
```cpp
consteval int id(int i) { return i; }
template <class T>
constexpr int f(T t) { return t + id(t); }   // f<int> is an immediate function by P2564R3
auto p = &f<int>;                             // error required: taking address of an immediate function
```
**Expected** (gcc 16.2.0): `error: taking address of an immediate function 'constexpr int f(T) [with T = int]'`
**Expected** (clang 23.1.7): `error: cannot take address of immediate function 'f<int>' outside of an immediate invocation`
**Got** (ftlc 0.5.5): compiles cleanly, rc=0.

## repro_runtime_call.cpp
```cpp
consteval int id(int i) { return i; }
template <class T>
constexpr int f(T t) { return t + id(t); }
int main() { volatile int x = 3; return f(x); }   // error required: f<int> is an immediate function
```
**Expected** (gcc): `error: call to consteval function 'f<int>(((int)x))' is not a constant expression`
**Expected** (clang): `error: call to immediate function 'f<int>' is not a constant expression`
**Got** (ftlc): compiles, runs, exits rc=6.

**Note**: FTM `__cpp_consteval` is 201811L in ftlc (`ftlc -std=c++23 -dM -E -x c++ /dev/null | grep __cpp_consteval`); gcc/clang 202211L.

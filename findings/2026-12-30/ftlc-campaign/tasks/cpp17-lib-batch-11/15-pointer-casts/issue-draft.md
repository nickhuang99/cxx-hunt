# issue-draft — shared_ptr *_pointer_cast: C++20 rvalue overloads leak into -std=c++17, and const_pointer_cast skips the const_cast well-formedness rule

## status
NEW — candidate, no duplicate found (see dedup-search.txt). Cross-check: #993 covers
reinterpret_pointer_cast's multiple-inheritance adjustment (still reproduces on 0.5.5,
probe_mi_reinterpret.cpp) — a different defect. Family: version-gate leaks (#1233, #1329, #1330).

## Version
- ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
- source snapshot HEAD 04df8fc49ed8 (`/tmp/rysana-os-ftlc-04df8fc`), src/rt/prelude/memory.hpp:803-845
- gcc 16.2.0, clang 23.1.7 (libstdc++ 11), `-std=c++17 -O0` on all three

## Defect 1 — rvalue cast overloads (since C++20) accepted in C++17 and they move the source

cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/pointer_cast.html`:
overloads (2),(4),(6),(8) — `shared_ptr<T> *_pointer_cast(shared_ptr<U>&& r)` — are **(since C++20)**.
C++17 only has the `const shared_ptr<U>&` overloads, so the source must not be modified.

```cpp
// probe_rvalue.cpp
#include <memory>
#include <cstdio>
struct B { virtual ~B(){} };
struct D : B {};
int main(){
  auto d = std::make_shared<D>();
  auto b = std::static_pointer_cast<B>(std::move(d));
  printf("b=%d d_empty=%d\n", (int)(b != nullptr), (int)(d == nullptr));
  return (d == nullptr) ? 1 : 0;
}
```

| compiler | cc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `b=1 d_empty=0` (md5 dde5eac7a0a5) |
| clang 23.1.7 | 0 | 0 | `b=1 d_empty=0` (same) |
| **ftlc 0.5.5** | 0 | **1** | `b=1 d_empty=1` (md5 1b98a425ac1c) |

`dynamic_pointer_cast<B>(std::move(d))` behaves the same (ftlc moves the source, gcc/clang do not).
Under `-std=c++20` all three agree (`d_empty=1`).

Root cause: memory.hpp declares the rvalue overloads unconditionally:
```
822: template <class T, class U> shared_ptr<T> static_pointer_cast(shared_ptr<U>&& o) {
830: template <class T, class U> shared_ptr<T> dynamic_pointer_cast(shared_ptr<U>&& o) {
840: template <class T, class U> shared_ptr<T> const_pointer_cast(shared_ptr<U>&& o) {
843: template <class T, class U> shared_ptr<T> reinterpret_pointer_cast(shared_ptr<U>&& o) {
```
No `#if __cplusplus > 201703L` gate (libstdc++ gates them at shared_ptr.h:736
`#if __cplusplus > 201703L`), so under `-std=c++17` the rvalue overload wins overload resolution
over the const& one and mutates the caller's shared_ptr.

## Defect 2 — const_pointer_cast accepts an ill-formed const_cast

[util.smartptr.shared.cast] p5,6: behavior is undefined unless
`const_cast<T*>((U*)nullptr)` is well formed. With `U = B` (polymorphic base) and `T = D`
(derived), `const_cast<D*>(B*)` is ill-formed.

```cpp
// probe_const_cast.cpp
#include <memory>
struct B { virtual ~B() {} };
struct D : B {};
int main(){
  auto b = std::make_shared<B>();
  auto d = std::const_pointer_cast<D>(b);
  return d ? 0 : 0;
}
```

| compiler | cc |
|---|---|
| gcc 16.2.0 | 1 (`error: invalid 'const_cast' from type 'B*' to type 'D*'`) |
| clang 23.1.7 | 1 (`error: const_cast from 'B *' to 'D *' is not allowed`) |
| **ftlc 0.5.5** | **0** (accepted, run=0) |

Root cause: memory.hpp:820
`template <class T, class U> shared_ptr<T> const_pointer_cast(const shared_ptr<U>& o) { return static_pointer_cast<T>(o); }`
— implemented via static_pointer_cast instead of `const_cast<Y*>(r.get())`, so the ill-formedness
is never diagnosed. Same for the rvalue overload at :840.

## Positive control
case.cpp (all four casts on the const& overload, failure dynamic cast, null source, ownership/use_count,
noexcept + return-type static_asserts) is cc=0/run=0 on all three with identical md5 ef9206424e83.

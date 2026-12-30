# issue-draft — KNOWN #1485 — qualified template-id typedef direct-initialized with a functional cast rejected

status: KNOWN (no new issue)

feature: std::exponential_distribution<RealType>::exponential_distribution (lib-088/07-numeric-random-exponential-distribution-exponential-distribution)

version: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags -std=c++11 -O0

## repro_min.cpp
```cpp
template<class T> struct S { typedef int T2; };
int main() { S<int>::T2 x(S<int>::T2(3)); return x == 3 ? 0 : 1; }
```

## standard basis
ISO C++11 [dcl.init]/16 + [expr.type.conv]; cppreference numeric/random/*/param_type (each distribution's nested param_type ctor).

## dedup
q=repo:rysana-os/ftlc -std=c++11 header -> hit #1485 [open]
  #1485 open  C++11: qualified template-id typedef direct-initialized with a functional cast of the same type is rejected (expected ')' but found '(') — breaks std::*_distribution::param_type
-> SAME issue (already filed). Recorded as known #1485, no new issue-draft body beyond this one.

## observed
| compiler | cc | run | md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 998c266c1a5e |
| clang 23.1.7 | 0 | 0 | 998c266c1a5e |
| ftlc 0.5.5 | 1 | n/a | - |

# issue-draft — __cplusplus is 202302L under -std=c++11 (should be 201103L, [cpp.predefined])

status: NEW candidate (HP 复核后再提; worker 不自行提 issue)

feature: C++ Standard Library headers (lib-081/05-header)

version: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags -std=c++11 -O0

## repro_min.cpp
```cpp
// minimal repro: __cplusplus value under -std=c++11
#include <cstdio>
int main(){ std::printf("%ld\n", (long)__cplusplus); return 0; }
```

## standard basis
ISO C++11 [cpp.predefined] 16.8: __cplusplus = 201103L for C++11 (aka 199711L before C++98-amd/201103L). cppreference `meta.html` / `cpp/predefined_macro.html`.

## dedup
q=repo:rysana-os/ftlc __cplusplus -> 10 hits, none about the macro VALUE (all about conditional compilation / throw(T) / char8_t / auto{1,2})
q=repo:rysana-os/ftlc __cplusplus+202302 -> 0 hits (param dropped, total_count 0 per q=202302)
q=repo:rysana-os/ftlc __cplusplus+macro+value -> 1 (#1218 unrelated: removed dynamic exception specification)
q=repo:rysana-os/ftlc version+gate+__cplusplus -> 0

## observed
| compiler | cc | run | md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3f6189593bef |
| clang 23.1.7 | 0 | 0 | 3f6189593bef |
| ftlc 0.5.5 | 0 | 0 | a12d9c77c00d |

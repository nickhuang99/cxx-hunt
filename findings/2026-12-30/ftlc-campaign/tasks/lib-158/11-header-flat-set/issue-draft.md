# Issue draft — lib-158: <flat_set>

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 22.1.8 on `<flat_set>` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 22.1.8 + libstdc++16.2.0 headers)
- gcc  cc=1 run_rc=None md5=
- clang cc=1 run_rc=None md5=
- ftlc cc=0 run_rc=0 md5=dde3a3e914b5
- note: gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc=0 clang=0? no ; gcc: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: ‘flat_set’ is not a member of ‘std’ | clang: /home/nick/workspace/01a2cbff-05a5-7de3-917a-a2ebe447bca8/findings/2026-12-30/ftlc-campaign/tasks/lib-158/11-header-flat-set/case.cpp:4:10: error: no member named 'flat_set' in namespace 'std'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <flat_set>
#include <cstdio>
int main() {
    std::flat_set<int> s;
    s.insert(3); s.insert(1); s.insert(1);
    printf("%d %d\n", (int)s.size(), *s.begin());
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#2', '#9', '#80', '#89']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.

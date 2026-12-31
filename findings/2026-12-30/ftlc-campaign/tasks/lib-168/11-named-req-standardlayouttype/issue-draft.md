# Issue draft — lib-168: StandardLayoutType

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `StandardLayoutType` under `-std=c++11 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=1
- clang cc=1
- ftlc cc=0
- note: gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-168/11-named-req-standardlayouttype/case.cpp:6:10: error: 'printf' is not a member of 'std' | clang: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-168/11-named-req-standardlayouttype/case.cpp:6:10: error: no member named 'printf' in namespace 'std'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <type_traits>
#include <cstddef>
struct SL { int a; char b; int c; };
struct NotSL { int a; private: int b; };
int main() {
    std::printf("sl=%d notsl=%d off_b=%d\n", (int)std::is_standard_layout<SL>::value,
                (int)std::is_standard_layout<NotSL>::value, (int)offsetof(SL, b));
    return 0;
}
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#26', '#86', '#217', '#279']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++11`.

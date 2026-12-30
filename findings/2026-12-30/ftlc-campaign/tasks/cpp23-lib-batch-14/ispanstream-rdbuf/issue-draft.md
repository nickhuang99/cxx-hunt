# Issue draft — basic_ispanstream::rdbuf() is not noexcept (spec: `std::basic_spanbuf<CharT,Traits>* rdbuf() const noexcept`)

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub search API + 本地快照 1274 issues: 无重复。
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 accept the code (cc=0).
**类别**: std library / <spanstream> — basic_ispanstream::rdbuf noexcept specification (P0448R4).

### repro_min.cpp
```cpp
#include <spanstream>
#include <span>
#include <utility>
#include <type_traits>
// cppreference: std::basic_spanbuf<CharT,Traits>* rdbuf() const noexcept;  (since C++23)
static_assert(noexcept(std::declval<std::ispanstream&>().rdbuf()), "rdbuf() must be noexcept");
int main(){}
```

**Expected**: noexcept(std::declval<std::ispanstream&>().rdbuf()) == true; gcc 16.2.0 / clang 23.1.7: cc=0.
**Got**: ftlc 0.5.5: cc=1 `error: static assertion failed: rdbuf() must be noexcept` (rd.cpp: ispanstream rdbuf noexcept=0, spanstream rdbuf noexcept=0; gcc: both 1).

**证据**: case.cpp 三方实测见 result.txt（case 本身三方 cc=0 输出一致；差异只在 static_assert / noexcept 规格断言）。
**标准引用**: cppreference 本地镜像 cpp/io/basic_ispanstream/rdbuf.html ; P0448R4 (C++23 <spanstream>).

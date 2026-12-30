# Issue draft — std::is_copy_assignable_v<std::spanbuf> is true although [spanbuf.ctor] deletes copy assignment

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub search API + 本地快照 1274 issues: 无重复。
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 accept the code (cc=0).
**类别**: std library / <spanstream> — basic_spanbuf special member functions not deleted (P0448R4).

### repro_min.cpp
```cpp
#include <spanstream>
#include <type_traits>
// cppreference: basic_spanbuf& operator=( const basic_spanbuf& ) = delete;  (since C++23)
static_assert(!std::is_copy_assignable_v<std::spanbuf>, "basic_spanbuf copy assignment must be deleted");
int main(){}
```

**Expected**: std::is_copy_assignable_v<std::spanbuf> == false; gcc/clang: static_assert passes (cc=0).
**Got**: ftlc 0.5.5: cc=1 `error: static assertion failed: basic_spanbuf copy assignment must be deleted` (plus warning); probe tr.cpp is_copy_assignable_v=1. copyprobe: `std::spanbuf c; c = a;` compiles+runs and re-points c at a's buffer (c.span().data()==buf).

**证据**: case.cpp 三方实测见 result.txt（case 本身三方 cc=0 输出一致；差异只在 static_assert / noexcept 规格断言）。
**标准引用**: cppreference 本地镜像 cpp/io/basic_spanbuf/operator=.html ; P0448R4 (C++23 <spanstream>).

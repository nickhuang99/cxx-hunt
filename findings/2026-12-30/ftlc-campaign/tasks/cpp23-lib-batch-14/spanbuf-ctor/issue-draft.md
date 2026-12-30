# Issue draft — std::is_copy_constructible_v<std::spanbuf> is true (copy constructor is accepted) although [spanbuf.ctor] deletes it

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — GitHub search API + 本地快照 1274 issues: 无重复。
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 accept the code (cc=0).
**类别**: std library / <spanstream> — basic_spanbuf special member functions not deleted (P0448R4).

### repro_min.cpp
```cpp
#include <spanstream>
#include <type_traits>
// cppreference: basic_spanbuf( const basic_spanbuf& ) = delete;  (4) (since C++23)
static_assert(!std::is_copy_constructible_v<std::spanbuf>, "basic_spanbuf copy ctor must be deleted");
int main(){}
```

**Expected**: std::is_copy_constructible_v<std::spanbuf> == false; gcc 16.2.0 / clang 23.1.7: static_assert passes (cc=0). A copy `std::spanbuf b = a;` is rejected by gcc/clang.
**Got**: ftlc 0.5.5: cc=1 `error: static assertion failed: basic_spanbuf copy ctor must be deleted`. Probe tr.cpp: is_copy_constructible_v=1, is_copy_assignable_v=1 (gcc/clang: both 0); a copy probe actually compiles and runs: `std::spanbuf b = a;` shares the SAME buffer pointer with a (buf=xyZd, a.span().data()==buf, c.span().data()==buf) — deep copy is not performed, the copy is an aliasing copy the standard forbids (P0448R4 [spanbuf.ctor]/4 `basic_spanbuf(const basic_spanbuf&) = delete`).

**证据**: case.cpp 三方实测见 result.txt（case 本身三方 cc=0 输出一致；差异只在 static_assert / noexcept 规格断言）。
**标准引用**: cppreference 本地镜像 cpp/io/basic_spanbuf/basic_spanbuf.html ; P0448R4 (C++23 <spanstream>).

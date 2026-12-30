# assign_range — 判定: DIFF

**特性**：basic_string::assign_range (via [string.capacity]) — container-compatible-range
**为什么引入 / 文档**：cppreference `string/basic_string/assign_range`: any `container-compatible-range<CharT>` — includes views (filter/iota) and `std::ranges::subrange`.
**引用**：cppreference en/cpp/string/basic_string/assign_range.html ; ISO 21.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=5169efe6a4a592afce78791a9d751000 out='ABDE|4 234 qr\n'
run clang rc=0 md5=5169efe6a4a592afce78791a9d751000 out='ABDE|4 234 qr\n'
run ftlc  rc=not_run
compile_err_first(ftlc): assign_range/case.cpp:13:4: error: no matching function: the argument has no implicit conversion to a s
```

**repro_min.cpp**：
```
#include <string>
#include <ranges>
#include <cstdio>
int main(){
  const char* p = "XYZ";
  std::string s = "abc";
  s.assign_range(std::ranges::subrange(p, p+2));
  std::printf("%s\n", s.c_str());
}
```

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=d9c4c301291e63e7e4b14f4f95c55c23 out='XY\n'
run clang rc=0 md5=d9c4c301291e63e7e4b14f4f95c55c23 out='XY\n'
run ftlc  rc=not_run
compile_err_first(ftlc): assign_range/repro_min.cpp:7:4: error: no matching function: the argument has no implicit conversion to
```

## 判定：DIFF

filter-view（input range）在 ftlc 上三方一致；`std::ranges::subrange` 被 ftlc cc=1 拒绝 `no matching function: the argument has no implicit conversion to a string`，gcc=clang cc=0 输出 `XY`（repro_min.cpp）。

复查：assign_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

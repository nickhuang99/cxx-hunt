# basic_string-append_range — 判定: DIFF

**特性**：basic_string::append_range (C++23, P1206R7)
**为什么引入 / 文档**：cppreference `string/basic_string/append_range`: `template<container-compatible-range<CharT> R> constexpr basic_string& append_range(R&& rg)` on `basic_string<CharT,Traits,Allocator>` — applies to every CharT (wstring/u16string/u32string include the same member).
**引用**：cppreference en/cpp/string/basic_string/append_range.html ; ISO 21.3.3 [basic.string] ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=9a02735bbe5372eb76433953c6d128fd out='abcd|1 4\n'
run clang rc=0 md5=9a02735bbe5372eb76433953c6d128fd out='abcd|1 4\n'
run ftlc  rc=not_run
compile_err_first(ftlc): basic_string-append_range/case.cpp:11:5: error: no member function named 'append_range' in 'std::basic_
```

**repro_min.cpp**：
```
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::wstring w = L"ab";
  w.append_range(std::wstring_view(L"XY"));
  std::printf("%zu\n", w.size());
}
```

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=48a24b70a0b376535542b996af517398 out='4\n'
run clang rc=0 md5=48a24b70a0b376535542b996af517398 out='4\n'
run ftlc  rc=not_run
compile_err_first(ftlc): basic_string-append_range/repro_min.cpp:6:5: error: no member function named 'append_range' in 'std::ba
```

## 判定：DIFF

std::string + vector 三方一致；两个 DIFF：(1) std::wstring 上 `w.append_range(wstring_view)` ftlc cc=1 `no member function named 'append_range' in 'std::basic_string<wchar_t>'`，gcc=clang cc=0；assign_range/insert_range/replace_with_range 在 wstring/u16string/u32string 上同样缺失（见 issue-draft.md 实测表）。(2) 传 subrange 到 std::string::append_range 亦被拒（同 assign_range 一族）。

复查：basic_string-append_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

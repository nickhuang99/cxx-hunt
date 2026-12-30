# basic_string-assign_range — 判定: DIFF

**特性**：basic_string::assign_range (C++23, P1206R7)
**为什么引入 / 文档**：cppreference `string/basic_string/assign_range`: `template<container-compatible-range<CharT> R> constexpr basic_string& assign_range(R&& rg)` — replace contents from any range whose reference converts to CharT.
**引用**：cppreference en/cpp/string/basic_string/assign_range.html ; ISO 21.3.3.3 [string.capacity] / P1206R7 (container-compatible-range).

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=9d24fe7ff453992c10a30b8be4b1501d out='abc|3 234|3 1\n'
run clang rc=0 md5=9d24fe7ff453992c10a30b8be4b1501d out='abc|3 234|3 1\n'
run ftlc  rc=not_run
compile_err_first(ftlc): basic_string-assign_range/case.cpp:18:4: error: no matching function: the argument has no implicit conv
```

**repro_min.cpp**：
```
#include <string>
#include <ranges>
#include <cstdio>
int main(){
  std::string src = "0123456", s = "abc";
  s.assign_range(std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s\n", s.c_str());
}
```

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=e42bb897d0afcdb1f1c46fb5e0c1ad22 out='234\n'
run clang rc=0 md5=e42bb897d0afcdb1f1c46fb5e0c1ad22 out='234\n'
run ftlc  rc=not_run
compile_err_first(ftlc): basic_string-assign_range/repro_min.cpp:6:4: error: no matching function: the argument has no implicit
```

**neg.cpp**：
```
#include <string>
#include <vector>
int main(){
  std::string s;
  std::vector<char> v{'a'};
  int* p = nullptr;
  s.assign_range(p);   // int* is not a container-compatible-range<char>
  return 0;
}
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=1
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=not_run
compile_err_first(gcc): basic_string-assign_range/neg.cpp:7:17: error: no matching function for call to 'std::__cxx11::basic_st
compile_err_first(clang): basic_string-assign_range/neg.cpp:7:5: error: no matching member function for call to 'assign_range'
compile_err_first(ftlc): basic_string-assign_range/neg.cpp:7:20: error: no matching function for call to 'begin(int*)'
```

## 判定：DIFF

case.cpp 用 std::array<char,3> 时三方一致；向 assign_range 传入 `std::ranges::subrange` 时 ftlc cc=1 `no matching function: the argument has no implicit conversion to a string`，gcc=clang cc=0 输出 `234`（repro_min.cpp）。

复查：basic_string-assign_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

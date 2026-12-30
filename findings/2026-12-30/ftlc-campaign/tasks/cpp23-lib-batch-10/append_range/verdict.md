# append_range — 判定: DIFF

**特性**：basic_string::append_range (container-compatible-range)
**为什么引入 / 文档**：cppreference `string/basic_string/append_range`: appends every char of a container-compatible-range.
**引用**：cppreference en/cpp/string/basic_string/append_range.html ; ISO 21.3.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=8441517ecf050ea3d3579f08d2fb9719 out='x0123 x0123yz x0123yzy x0123yzy|8\n'
run clang rc=0 md5=8441517ecf050ea3d3579f08d2fb9719 out='x0123 x0123yz x0123yzy x0123yzy|8\n'
run ftlc  rc=not_run
compile_err_first(ftlc): append_range/case.cpp:14:4: error: no matching function: the argument has no implicit conversion to a s
```

**repro_min.cpp**：
```
#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "abc";
  std::vector<char> v{'1','2'};
  s.append_range(std::ranges::subrange(v.begin(), v.end()));
  std::printf("%s\n", s.c_str());
}
```

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=8ee584b0ec6dde652587b2839587f519 out='abc12\n'
run clang rc=0 md5=8ee584b0ec6dde652587b2839587f519 out='abc12\n'
run ftlc  rc=not_run
compile_err_first(ftlc): append_range/repro_min.cpp:8:4: error: no matching function: the argument has no implicit conversion to
```

## 判定：DIFF

iota view、std::string 左值、empty<char> 三方一致；`std::ranges::subrange` 被 ftlc cc=1 拒绝（`no matching function: the argument has no implicit conversion to a string`），gcc=clang cc=0 输出 `abc12`（repro_min.cpp）。

复查：append_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

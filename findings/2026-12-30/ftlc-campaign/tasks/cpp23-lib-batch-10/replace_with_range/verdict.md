# replace_with_range — 判定: DIFF

**特性**：basic_string::replace_with_range (container-compatible-range)
**为什么引入 / 文档**：cppreference `string/basic_string/replace_with_range`: replaces [first,last) with the chars of a container-compatible-range.
**引用**：cppreference en/cpp/string/basic_string/replace_with_range.html ; ISO 21.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=03ed13d5e2b8b2aaf89c55ba3cd48dae out='01BC6789 abcBC6789 a9|2\n'
run clang rc=0 md5=03ed13d5e2b8b2aaf89c55ba3cd48dae out='01BC6789 abcBC6789 a9|2\n'
run ftlc  rc=not_run
compile_err_first(ftlc): replace_with_range/case.cpp:9:4: error: no matching function: the argument has no implicit conversion t
```

**repro_min.cpp**：
```
#include <string>
#include <ranges>
#include <cstdio>
int main(){
  std::string src = "0123456", s = "abcdef";
  s.replace_with_range(s.begin()+1, s.begin()+3, std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s\n", s.c_str());
}
```

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=baf65eae1bd5f1c97856348ef01083bd out='a234def\n'
run clang rc=0 md5=baf65eae1bd5f1c97856348ef01083bd out='a234def\n'
run ftlc  rc=not_run
compile_err_first(ftlc): replace_with_range/repro_min.cpp:6:4: error: no matching function: the argument has no implicit convers
```

## 判定：DIFF

iota view / 空 vector 三方一致；`std::ranges::subrange` 被 ftlc cc=1 拒绝，gcc=clang cc=0 输出 `a234def`（repro_min.cpp）。

复查：replace_with_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

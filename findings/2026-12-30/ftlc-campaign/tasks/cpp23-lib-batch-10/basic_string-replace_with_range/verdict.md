# basic_string-replace_with_range — 判定: DIFF

**特性**：basic_string::replace_with_range (C++23, P1206R7)
**为什么引入 / 文档**：cppreference `string/basic_string/replace_with_range`: `template<container-compatible-range<CharT> R> constexpr basic_string& replace_with_range(const_iterator first, const_iterator last, R&& rg)`.
**引用**：cppreference en/cpp/string/basic_string/replace_with_range.html ; ISO 21.3.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=ca13a2b2c3ab9aecc3410641684a67c0 out='hello_|1 ello_|5 ello_!\n'
run clang rc=0 md5=ca13a2b2c3ab9aecc3410641684a67c0 out='hello_|1 ello_|5 ello_!\n'
run ftlc  rc=0 md5=ca13a2b2c3ab9aecc3410641684a67c0 out='hello_|1 ello_|5 ello_!\n'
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
compile_err_first(ftlc): basic_string-replace_with_range/repro_min.cpp:6:4: error: no matching function: the argument has no imp
```

**neg.cpp**：
```
#include <string>
#include <vector>
int main(){
  std::string s = "ab";
  std::vector<char> v{'c'};
  s.replace_with_range(0, 1, v);  // must be iterator pair
  return 0;
}
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=1
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=not_run
compile_err_first(gcc): basic_string-replace_with_range/neg.cpp:6:23: error: no matching function for call to 'std::__cxx11::ba
compile_err_first(clang): basic_string-replace_with_range/neg.cpp:6:5: error: no matching member function for call to 'replace_wi
compile_err_first(ftlc): basic_string-replace_with_range/neg.cpp:6:5: error: no matching member function for call to 'replace_wi
```

## 判定：DIFF

case.cpp（vector）+ neg.cpp（非迭代器位置，三方都拒 cc=1）一致；repro_min.cpp 传 `std::ranges::subrange` → ftlc cc=1 `no matching function: the argument has no implicit conversion to a string`，gcc=clang cc=0 输出 `a234def`。

复查：basic_string-replace_with_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

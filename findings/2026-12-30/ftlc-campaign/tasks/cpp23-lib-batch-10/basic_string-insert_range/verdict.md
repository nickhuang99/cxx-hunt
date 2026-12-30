# basic_string-insert_range — 判定: DIFF

**特性**：basic_string::insert_range (C++23, P1206R7)
**为什么引入 / 文档**：cppreference `string/basic_string/insert_range`: `template<container-compatible-range<CharT> R> constexpr iterator insert_range(const_iterator pos, R&& rg)` — insert chars from rg before pos; pos must be a const_iterator, there is NO integer-position overload.
**引用**：cppreference en/cpp/string/basic_string/insert_range.html ; ISO 21.3.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=5b3dbbdefd93fb09721dd773abfe281d out='hXYello|7|X hXYello|1 hXYello!\n'
run clang rc=0 md5=5b3dbbdefd93fb09721dd773abfe281d out='hXYello|7|X hXYello|1 hXYello!\n'
run ftlc  rc=0 md5=5b3dbbdefd93fb09721dd773abfe281d out='hXYello|7|X hXYello|1 hXYello!\n'
```

**repro_min.cpp**：
```
#include <string>
#include <vector>
int main(){
  std::string s = "a";
  std::vector<char> v{'b'};
  s.insert_range(0, v);   // 0 is not a const_iterator; gcc/clang reject at compile time
  return 0;
}
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=-6 md5=d41d8cd98f00b204e9800998ecf8427e out=''
compile_err_first(gcc): basic_string-insert_range/repro_min.cpp:6:17: error: no matching function for call to 'std::__cxx11::ba
compile_err_first(clang): basic_string-insert_range/repro_min.cpp:6:5: error: no matching member function for call to 'insert_ran
```

**neg.cpp**：
```
#include <string>
#include <vector>
int main(){
  std::string s = "a";
  std::vector<char> v{'b'};
  s.insert_range(0, v);  // position must be an iterator, not size_type
  return 0;
}
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=-6 md5=d41d8cd98f00b204e9800998ecf8427e out=''
compile_err_first(gcc): basic_string-insert_range/neg.cpp:6:17: error: no matching function for call to 'std::__cxx11::basic_st
compile_err_first(clang): basic_string-insert_range/neg.cpp:6:5: error: no matching member function for call to 'insert_range'
```

## 判定：DIFF

case.cpp（vector/subrange/空范围）三方一致。反例 neg.cpp = repro_min.cpp：`s.insert_range(0, v)`（位置是 int 不是迭代器）——gcc/clang cc=1 拒绝，ftlc cc=0 接受并在运行期 abort（SIGABRT, rc=-6, `basic_string::replace: __pos (which is 18446603341866369768) > this->size()`，因 at - data() 越界算成巨大无符号数）。

复查：basic_string-insert_range/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

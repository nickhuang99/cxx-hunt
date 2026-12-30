# basic_string-insert — 判定: DIFF

**特性**：basic_string::insert（既有成员；constexpr since C++20）
**为什么引入 / 文档**：cppreference `string/basic_string/insert`: overload list (1)-(11) in C++23 has NO `insert(const_iterator, const basic_string&)` and NO `insert(const_iterator, StringViewLike)`; the iterator-position overloads are (6) ch, (7) count,ch, (8) InputIt first,last, (9) initializer_list only.
**引用**：cppreference en/cpp/string/basic_string/insert.html (overload list (1)-(11) and 21.3.3.4 [string.insert]) ; ISO 21.3.3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=aa8a52a5693df1454aa1d7d1622f21ba out='aXYbc ##aXYbc #23#aXYbc #23#aXYbczzz S#23#aXYbczzz|S|1 S#23#aXYbczzz..|1\n'
run clang rc=0 md5=aa8a52a5693df1454aa1d7d1622f21ba out='aXYbc ##aXYbc #23#aXYbc #23#aXYbczzz S#23#aXYbczzz|S|1 S#23#aXYbczzz..|1\n'
run ftlc  rc=0 md5=aa8a52a5693df1454aa1d7d1622f21ba out='aXYbc ##aXYbc #23#aXYbc #23#aXYbczzz S#23#aXYbczzz|S|1 S#23#aXYbczzz..|1\n'
```

**repro_min.cpp**：
```
#include <string>
#include <cstdio>
int main(){
  std::string s = "ab", t = "XY";
  s.insert(s.begin(), t);   // no such overload in C++23: insert(iterator, string)
  std::printf("%s\n", s.c_str());
}
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=0 md5=9bf0cb86b1f74803663ede296187fcee out='XYab\n'
compile_err_first(gcc): basic_string-insert/repro_min.cpp:5:11: error: no matching function for call to 'std::__cxx11::basic_st
compile_err_first(clang): basic_string-insert/repro_min.cpp:5:5: error: no matching member function for call to 'insert'
```

## 判定：DIFF

case.cpp（合法的 (pos,ptr) (pos,count,ch) (sv,pos,count) (iterator,ch) (iterator,count,ch)）三方一致；repro_min.cpp `s.insert(s.begin(), t)`（iterator + std::string）：gcc=clang cc=1 `no matching function for call to insert`，ftlc cc=0 且运行输出 `XYab`——ftlc 接受了标准里不存在的重载。另测 `std::vector<int> v{1}; v.insert(0,2);` 在 ftlc cc=0 但运行 SIGSEGV (rc=139)，gcc/clang cc=1。

复查：basic_string-insert/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

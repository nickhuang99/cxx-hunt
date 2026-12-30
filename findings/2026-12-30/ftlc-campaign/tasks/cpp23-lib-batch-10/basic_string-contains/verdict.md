# basic_string-contains — 判定: DIFF

**特性**：basic_string::contains (C++23, P1679R3)
**为什么引入 / 文档**：cppreference `string/basic_string/contains`: overloads `contains(basic_string_view)`, `contains(CharT)`, `contains(const CharT*)`. An integer argument (e.g. 0) is AMBIGUOUS between CharT and const char* (null pointer constant) — gcc and clang reject.
**引用**：cppreference en/cpp/string/basic_string/contains.html ; ISO 21.3.3.3 ; P1679R3 ; over.ics.rank (null pointer constant vs integral conversion).

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=29d50d31a7eaa4a25c7e0b38e5688746 out='1101 111 10 1\n'
run clang rc=0 md5=29d50d31a7eaa4a25c7e0b38e5688746 out='1101 111 10 1\n'
run ftlc  rc=0 md5=29d50d31a7eaa4a25c7e0b38e5688746 out='1101 111 10 1\n'
```

**repro_min.cpp**：
```
#include <string>
#include <cstdio>
int main(){ std::string s = "abc"; std::printf("%d\n", (int)s.contains(0)); }
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=0 md5=897316929176464ebc9ad085f31e7284 out='0\n'
compile_err_first(gcc): basic_string-contains/repro_min.cpp:3:71: error: call of overloaded 'contains(int)' is ambiguous
compile_err_first(clang): basic_string-contains/repro_min.cpp:3:63: error: call to member function 'contains' is ambiguous
```

## 判定：DIFF

case.cpp 三方一致；repro_min.cpp = `s.contains(0)`（int 字面量，既是 char 候选又要走 const char* 空指针转换）gcc=clang cc=1 ambiguous，ftlc cc=0 且 run=0 打印 0（接受本该歧义拒绝的代码）。`contains(0L)` 同样被 ftlc 接受（见 contains slug）。

复查：basic_string-contains/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

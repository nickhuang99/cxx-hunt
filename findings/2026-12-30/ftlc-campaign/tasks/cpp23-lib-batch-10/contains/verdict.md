# contains — 判定: DIFF

**特性**：basic_string::contains (P1679R3) — 重复行，取独立反例
**为什么引入 / 文档**：cppreference `string/basic_string/contains`: `contains(CharT)` vs `contains(const CharT*)` — an integer argument like `0L` is ambiguous, a compiler must reject it.
**引用**：cppreference en/cpp/string/basic_string/contains.html ; ISO 21.3.3.3 ; P1679R3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=02a00a3f29e4596526e3b0c8eb20e912 out='1101 101 11\n'
run clang rc=0 md5=02a00a3f29e4596526e3b0c8eb20e912 out='1101 101 11\n'
run ftlc  rc=0 md5=02a00a3f29e4596526e3b0c8eb20e912 out='1101 101 11\n'
```

**repro_min.cpp**：
```
#include <string>
#include <cstdio>
int main(){ std::string s = "abc"; std::printf("%d\n", (int)s.contains(0L)); }
```

```
compile: gcc_cc=1 clang_cc=1 ftlc_cc=0
run gcc   rc=not_run
run clang rc=not_run
run ftlc  rc=0 md5=897316929176464ebc9ad085f31e7284 out='0\n'
compile_err_first(gcc): contains/repro_min.cpp:3:71: error: call of overloaded 'contains(long int)' is ambiguous
compile_err_first(clang): contains/repro_min.cpp:3:63: error: call to member function 'contains' is ambiguous
```

## 判定：DIFF

case.cpp（边界/空/嵌入 NUL）三方一致；repro_min.cpp `s.contains(0L)`：gcc=clang cc=1 ambiguous，ftlc cc=0 输出 0。

复查：contains/repro_min.cpp ；查重见 dedup-search.txt ；草稿见 issue-draft.md。

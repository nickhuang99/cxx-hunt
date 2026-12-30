# basic_string-append — 判定: 支持

**特性**：basic_string::append（既有成员，C++23 复用；constexpr since C++20）
**为什么引入 / 文档**：cppreference `string/basic_string/append`: overloads (1) count,ch (2) ptr,count (3) ptr (4) string (5) StringViewLike pos,count (6) string,pos,count ; constexpr since C++20.
**引用**：cppreference en/cpp/string/basic_string/append.html ; ISO 21.3.3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=f4c1bfb83c3e6e45e99493a293a007cd out='abb abbc abbcef abbcefhi abbcefhikl abbcefhikll abbcefhikllabbcefhikll|22\n'
run clang rc=0 md5=f4c1bfb83c3e6e45e99493a293a007cd out='abb abbc abbcef abbcefhi abbcefhikl abbcefhikll abbcefhikllabbcefhikll|22\n'
run ftlc  rc=0 md5=f4c1bfb83c3e6e45e99493a293a007cd out='abb abbc abbcef abbcefhi abbcefhikl abbcefhikll abbcefhikllabbcefhikll|22\n'
```

## 判定：支持

case.cpp（含自 append `s.append(s)`）三方 cc=0 run=0 md5 一致；constexpr 求值在三方 static_assert 通过（见 cmd.txt ck 测试集）。


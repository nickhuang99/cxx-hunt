# basic_string-ends_with — 判定: 支持

**特性**：basic_string::ends_with（C++20, P0457R4；C++23 复用）
**为什么引入 / 文档**：cppreference `string/basic_string/ends_with`: `ends_with(basic_string_view)`, `ends_with(CharT)`, `ends_with(const CharT*)`.
**引用**：cppreference en/cpp/string/basic_string/ends_with.html ; ISO 21.3.3 ; P0457R4.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=eb96ab11a618c89e317880d79f38620b out='111 11 01 1\n'
run clang rc=0 md5=eb96ab11a618c89e317880d79f38620b out='111 11 01 1\n'
run ftlc  rc=0 md5=eb96ab11a618c89e317880d79f38620b out='111 11 01 1\n'
```

## 判定：支持

case.cpp（含 static_assert constexpr 求值与空视图边界）三方 cc=0 run=0 md5 一致。


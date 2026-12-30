# basic_string_view-contains — 判定: 支持

**特性**：basic_string_view::contains (C++23, P1679R3)
**为什么引入 / 文档**：cppreference `string/basic_string_view/contains`: `constexpr bool contains(basic_string_view) const noexcept; contains(CharT); contains(const CharT*)` — constexpr since C++23.
**引用**：cppreference en/cpp/string/basic_string_view/contains.html ; ISO 21.4 ; P1679R3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=c31304c09510c8e7fc8584c31e6cad1a out='1101 101 01 1\n'
run clang rc=0 md5=c31304c09510c8e7fc8584c31e6cad1a out='1101 101 01 1\n'
run ftlc  rc=0 md5=c31304c09510c8e7fc8584c31e6cad1a out='1101 101 01 1\n'
```

## 判定：支持

case.cpp（char/视图/空串，含 static_assert constexpr 求值）三方 cc=0 run=0 md5 一致。


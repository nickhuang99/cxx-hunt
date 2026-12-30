# resize_and_overwrite — 判定: 支持

**特性**：basic_string::resize_and_overwrite (P1072R10)
**为什么引入 / 文档**：cppreference `string/basic_string/resize_and_overwrite`: `constexpr void resize_and_overwrite(size_type count, Operation op)` — the callback may write up to count chars into data() and returns the final length.
**引用**：cppreference en/cpp/string/basic_string/resize_and_overwrite.html ; ISO 21.3.3.3 ; P1072R10.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=ae38f7676c2aa8820088193c62f7194a out='n=16 0123456789|10 Q|1 0|1\n'
run clang rc=0 md5=ae38f7676c2aa8820088193c62f7194a out='n=16 0123456789|10 Q|1 0|1\n'
run ftlc  rc=0 md5=ae38f7676c2aa8820088193c62f7194a out='n=16 0123456789|10 Q|1 0|1\n'
```

## 判定：支持

case.cpp（从空串增长到 16、回调返回更短、count==0）三方 cc=0 run=0 md5 一致。


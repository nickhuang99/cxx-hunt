# basic_string-resize_and_overwrite — 判定: 支持

**特性**：basic_string::resize_and_overwrite (C++23, P1072R10)
**为什么引入 / 文档**：cppreference `string/basic_string/resize_and_overwrite`: `template<class Operation> constexpr void resize_and_overwrite(size_type count, Operation op)` — lets op write directly into the buffer and return the final size (avoids an extra copy/zero-fill).
**引用**：cppreference en/cpp/string/basic_string/resize_and_overwrite.html ; ISO 21.3.3.3 ; P1072R10.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=0b09f8ed46042f268093a81d101a1a61 out='n=10 Hi|2 Z|1 0|1\n'
run clang rc=0 md5=0b09f8ed46042f268093a81d101a1a61 out='n=10 Hi|2 Z|1 0|1\n'
run ftlc  rc=0 md5=0b09f8ed46042f268093a81d101a1a61 out='n=10 Hi|2 Z|1 0|1\n'
```

## 判定：支持

case.cpp 三方 cc=0 run=0 md5 一致；`__cpp_lib_string_resize_and_overwrite 202110L` 三方相同。回调收到的 n=count，返回长度决定最终 size，count 小时先截断——三方输出一致。


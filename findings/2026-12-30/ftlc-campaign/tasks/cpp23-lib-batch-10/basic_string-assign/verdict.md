# basic_string-assign — 判定: 支持

**特性**：basic_string::assign（既有成员；constexpr since C++20）
**为什么引入 / 文档**：cppreference `string/basic_string/assign`: (count,ch) (ptr,count) (ptr) (StringViewLike pos,count) (string pos,count) (first,last) self-assign safe.
**引用**：cppreference en/cpp/string/basic_string/assign.html ; ISO 21.3.3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=cee077143c3a9389d7c1bca839a09621 out='aaa hel world cde uv tu tu|2\n'
run clang rc=0 md5=cee077143c3a9389d7c1bca839a09621 out='aaa hel world cde uv tu tu|2\n'
run ftlc  rc=0 md5=cee077143c3a9389d7c1bca839a09621 out='aaa hel world cde uv tu tu|2\n'
```

## 判定：支持

case.cpp（6 个重载 + 自赋值 `s.assign(s)`）三方 cc=0 run=0 md5 一致。


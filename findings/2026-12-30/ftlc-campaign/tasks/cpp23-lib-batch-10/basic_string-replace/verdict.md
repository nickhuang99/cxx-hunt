# basic_string-replace — 判定: 支持

**特性**：basic_string::replace（既有成员；constexpr since C++20）
**为什么引入 / 文档**：cppreference `string/basic_string/replace`: (pos,count,ptr), (pos,count,count2,ch), (iter,iter,string), (pos,count,str,pos2,count2), (iter,iter,StringViewLike).
**引用**：cppreference en/cpp/string/basic_string/replace.html ; ISO 21.3.3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=590eb776b79d4706597fd0d00eb41acd out='01abc56789 ###abc56789 xx#abc56789 xZabc56789 QQZabc56789 PQZabc56789|11\n'
run clang rc=0 md5=590eb776b79d4706597fd0d00eb41acd out='01abc56789 ###abc56789 xx#abc56789 xZabc56789 QQZabc56789 PQZabc56789|11\n'
run ftlc  rc=0 md5=590eb776b79d4706597fd0d00eb41acd out='01abc56789 ###abc56789 xx#abc56789 xZabc56789 QQZabc56789 PQZabc56789|11\n'
```

## 判定：支持

case.cpp 6 个重载链式调用三方 cc=0 run=0 md5 一致。


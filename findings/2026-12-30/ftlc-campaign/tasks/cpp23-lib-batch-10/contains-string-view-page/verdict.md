# contains-string-view-page — 判定: 支持

**特性**：basic_string_view::contains (重复行，取宽字符 + 嵌入 NUL)
**为什么引入 / 文档**：cppreference `string/basic_string_view/contains`: same three overloads for any CharT (wstring_view exists) and embedded NUL handled via explicit-length string_view.
**引用**：cppreference en/cpp/string/basic_string_view/contains.html ; ISO 21.4 ; P1679R3.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=56504464ad55dcef1b3a818ab33dbd0c out='11 11 11\n'
run clang rc=0 md5=56504464ad55dcef1b3a818ab33dbd0c out='11 11 11\n'
run ftlc  rc=0 md5=56504464ad55dcef1b3a818ab33dbd0c out='11 11 11\n'
```

## 判定：支持

case.cpp（wstring_view::contains + 嵌入 NUL + const char* 终止符语义）三方 cc=0 run=0 md5 一致。


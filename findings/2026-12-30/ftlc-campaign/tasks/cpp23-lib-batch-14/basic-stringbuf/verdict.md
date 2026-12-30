# basic-stringbuf — 判定: 支持

**特性**：basic_stringbuf (P0408R7, C++23)
**为什么引入 / 文档**：P0408R7: basic_stringbuf constructors from string / string&& (in|out), view() const (C++20), move semantics, str() rvalue overload, get_allocator(); why: in-place buffer without copying.
**引用**：cppreference 本地镜像 en/cpp/io/basic_stringbuf.html ; ISO/C++23 P0408R7

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=d7b9c57bd43d3db08c42a7e519a6e3c6 / clang rc=0 md5=d7b9c57bd43d3db08c42a7e519a6e3c6 / ftlc rc=0 md5=d7b9c57bd43d3db08c42a7e519a6e3c6
out = 'A:3|abc\nB:i\nC:xyz|3|0\nD:3|abc\nE:3|abc\nF:200|ar\nG:1\nI:200\nJ:tail|-1\n'
→ 三方输出/binary rc 完全一致

## 判定依据（支持）
- 三方（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）编译 rc=0 且运行输出逐字节一致（md5 相同）。
- 备注：`std::stringbuf::view()` 等 C++20/P0408R7 成员在 ftlc 与 gcc/clang 输出一致；`__cpp_lib_spanstream` 202106L 三方一致。
- FTM：#701 相关的 `__cpp_lib_print` 202207L(ftlc) vs 202406L(gcc/clang) 属 known #701，不重报。

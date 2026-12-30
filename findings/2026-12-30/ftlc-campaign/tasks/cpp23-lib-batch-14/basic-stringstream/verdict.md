# basic-stringstream — 判定: 支持

**特性**：basic_stringstream::basic_stringstream (P0408R7, C++23)
**为什么引入 / 文档**：P0408R7 (C++20, listed C++23 on the member table) efficient stringstream: owning std::string constructors (const string&, string&&), str() rvalue overload and view(); why: avoid the copy that the C++11 constructor+str() pair imposed; tested here under -std=c++23 with the C++23 library surface.
**引用**：cppreference 本地镜像 en/cpp/io/basic_stringstream/basic_stringstream.html ; ISO/C++23 P0408R7

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=eb236ce6fb9dd9dde2af561dd775bb52 / clang rc=0 md5=eb236ce6fb9dd9dde2af561dd775bb52 / ftlc rc=0 md5=eb236ce6fb9dd9dde2af561dd775bb52
out = 'A:abc 123|good=1\nB:init|7|eof=1\nC:hello!\nD:hello!\nE:x|3\nF:6|hel\nG:1.5 1\n'
→ 三方输出/binary rc 完全一致

## 判定依据（支持）
- 三方（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）编译 rc=0 且运行输出逐字节一致（md5 相同）。
- FTM：#701 相关的 `__cpp_lib_print` 202207L(ftlc) vs 202406L(gcc/clang) 属 known #701，不重报。

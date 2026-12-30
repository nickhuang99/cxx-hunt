# vprint-unicode — 判定: 支持

**特性**：vprint_unicode(std::ostream) (P2093R14, C++23)
**为什么引入 / 文档**：P2093R14 formatted output via std::ostream: vprint_unicode(os, fmt, args) formats with vformat(os.getloc(),...) and writes to os, using native Unicode API only for Unicode-only terminals. why: lets std::format output integrate with stream error state/locale without <print>'s stdout-only limitation.
**引用**：cppreference 本地镜像 en/cpp/io/basic_ostream/vprint_unicode.html ; ISO/C++23 P2093R14

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=97250ed1759d14240303f6d4b140421c / clang rc=0 md5=97250ed1759d14240303f6d4b140421c / ftlc rc=0 md5=97250ed1759d14240303f6d4b140421c
out = 'A:len=17 [hello world #42  ]\nB:format_error=1\nC:bad=1\nD:[hello world #42  world]\n'
→ 三方输出/binary rc 完全一致

## 判定依据（支持）
- 三方（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）编译 rc=0 且运行输出逐字节一致（md5 相同）。
- FTM：#701 相关的 `__cpp_lib_print` 202207L(ftlc) vs 202406L(gcc/clang) 属 known #701，不重报。

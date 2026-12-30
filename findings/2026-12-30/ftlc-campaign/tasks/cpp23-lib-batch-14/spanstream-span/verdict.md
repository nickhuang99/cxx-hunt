# spanstream-span — 判定: 支持

**特性**：basic_spanstream::span (P0448R4, C++23)
**为什么引入 / 文档**：P0448R4: basic_spanstream::span() const / span(span<CharT>) / span(SpanLike&&) re-target the underlying buffer.
**引用**：cppreference 本地镜像 en/cpp/io/basic_spanstream/span.html ; ISO/C++23 P0448R4

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=2be42c41d56f80ab7bce4187bc4f0d82 / clang rc=0 md5=2be42c41d56f80ab7bce4187bc4f0d82 / ftlc rc=0 md5=2be42c41d56f80ab7bce4187bc4f0d82
out = 'A:3|abc\nB:2|XY\nC:Rangebuf|1\n'
→ 三方输出/binary rc 完全一致

## 判定依据（支持）
- 三方（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）编译 rc=0 且运行输出逐字节一致（md5 相同）。
- FTM：#701 相关的 `__cpp_lib_print` 202207L(ftlc) vs 202406L(gcc/clang) 属 known #701，不重报。

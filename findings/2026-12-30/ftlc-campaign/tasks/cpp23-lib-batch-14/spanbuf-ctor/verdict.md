# spanbuf-ctor — 判定: DIFF

**特性**：basic_spanbuf::basic_spanbuf (P0448R4, C++23)
**为什么引入 / 文档**：P0448R4: basic_spanbuf constructors — default, openmode, (span<CharT>, openmode), deleted copy, move.
**引用**：cppreference 本地镜像 en/cpp/io/basic_spanbuf/basic_spanbuf.html ; ISO/C++23 P0448R4

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=aa835bd1e4e5b3163329a40bf9ee5ae7 / clang rc=0 md5=aa835bd1e4e5b3163329a40bf9ee5ae7 / ftlc rc=0 md5=aa835bd1e4e5b3163329a40bf9ee5ae7
out = 'A:0|1\nB:0|1\nC:3|hey\nD:3\nE:3\nF:traits=1\n'
→ 三方输出/binary rc 完全一致

**repro_min.cpp**（规格断言：static_assert / noexcept）三方 compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
ftlc err: repro_min.cpp:4:15: error: static assertion failed: basic_spanbuf copy ctor must be deleted
gcc/clang: cc=0 (repro 通过)


**copy_probe.cpp**（实际复制发生的行为，非仅 trait）：ftlc cc=0 运行输出 `a:2 b:3 buf=xyZd same_ptr=1`（复制与原件共享同一 buffer）；gcc/clang：`use of deleted function 'std::basic_spanbuf<char>::basic_spanbuf(const std::basic_spanbuf<char>&)'`，cc=1。

## 判定依据（DIFF: gcc = clang ≠ ftlc）
- 标准/文档要求：[spanbuf.ctor]/4 `basic_spanbuf( const basic_spanbuf& ) = delete;` — copy must be deleted
- 实测差异：ftlc declares a copy constructor (is_copy_constructible_v<std::spanbuf> == true) AND copying actually aliases the same buffer (copyprobe: `std::spanbuf b = a;` compiles, runs, b.span().data()==a.span().data()==buf; no diagnostic). gcc/clang reject `std::spanbuf b = a;` and the repro static_assert passes. Known duplicates: none found (see dedup-search.txt).
- 最小复现：repro_min.cpp
- 查重：见 dedup-search.txt — GitHub search API + 本地 1274 issues 快照，无重复；状态：candidate NEW
- 备注：case.cpp 的正面功能三方一致（都支持）；DIFF 仅在属性/签名规格（deleted 复制 / noexcept）层面暴露。

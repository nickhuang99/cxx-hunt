# ispanstream-rdbuf — 判定: DIFF

**特性**：basic_ispanstream::rdbuf (P0448R4, C++23)
**为什么引入 / 文档**：P0448R4: rdbuf() const noexcept returns the wrapped basic_spanbuf<CharT,Traits>*.
**引用**：cppreference 本地镜像 en/cpp/io/basic_ispanstream/rdbuf.html ; ISO/C++23 P0448R4

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=752522396c120fc0870d3eb0c65b351a / clang rc=0 md5=752522396c120fc0870d3eb0c65b351a / ftlc rc=0 md5=752522396c120fc0870d3eb0c65b351a
out = 'A:1|5\nB:h|5\nC:1\nD:const=1\n'
→ 三方输出/binary rc 完全一致

**repro_min.cpp**（规格断言：static_assert / noexcept）三方 compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
ftlc err: repro_min.cpp:6:15: error: static assertion failed: rdbuf() must be noexcept
gcc/clang: cc=0 (repro 通过)


**rd probe**：`noexcept(std::declval<std::ispanstream&>().rdbuf())` ftlc=0(false)、gcc/clang=1(true)；返回类型 `std::basic_spanbuf<char>*` 三方一致（case.cpp 的 D:const=1 行）。

## 判定依据（DIFF: gcc = clang ≠ ftlc）
- 标准/文档要求：[ispanstream.members] `std::basic_spanbuf<CharT,Traits>* rdbuf() const noexcept;`
- 实测差异：ftlc's rdbuf() is not noexcept: `noexcept(i.rdbuf())` == false (gcc/clang: true) → repro static_assert fails on ftlc only. Functionality (pointer identity, const overload, type) works identically all 3 (case.cpp md5 equal). No duplicate found.
- 最小复现：repro_min.cpp
- 查重：见 dedup-search.txt — GitHub search API + 本地 1274 issues 快照，无重复；状态：candidate NEW
- 备注：case.cpp 的正面功能三方一致（都支持）；DIFF 仅在属性/签名规格（deleted 复制 / noexcept）层面暴露。

# spanbuf-operator= — 判定: DIFF

**特性**：basic_spanbuf::operator= (P0448R4, C++23)
**为什么引入 / 文档**：P0448R4: basic_spanbuf move assignment; copy assignment is deleted.
**引用**：cppreference 本地镜像 en/cpp/io/basic_spanbuf/operator=.html ; ISO/C++23 P0448R4

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang: libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

**case.cpp** 三方：compile gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc rc=0 md5=cbe705dcb4f6da1e5832de3073b94877 / clang rc=0 md5=cbe705dcb4f6da1e5832de3073b94877 / ftlc rc=0 md5=cbe705dcb4f6da1e5832de3073b94877
out = 'A:1|3|1\nB:bbbZ\nC:4\nD:ok\n'
→ 三方输出/binary rc 完全一致

**repro_min.cpp**（规格断言：static_assert / noexcept）三方 compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
ftlc err: repro_min.cpp:4:15: error: static assertion failed: basic_spanbuf copy assignment must be deleted
gcc/clang: cc=0 (repro 通过)


**copy_probe.cpp**（实际复制赋值，非仅 trait）：ftlc cc=0 运行 `a:2 c:3 ba=xyZd bb=efgh same_ptr=1`（c = a 使 c 与 a 指向同一 buffer ba，c.sputn("Z") 改写 ba）；gcc/clang：`use of deleted function`，cc=1。

## 判定依据（DIFF: gcc = clang ≠ ftlc）
- 标准/文档要求：[spanbuf.ctor] copy assignment deleted
- 实测差异：ftlc declares copy assignment (is_copy_assignable_v<std::spanbuf> == true); `std::spanbuf c; c = a;` compiles+runs and re-points c at a's buffer. gcc/clang reject. No duplicate found.
- 最小复现：repro_min.cpp
- 查重：见 dedup-search.txt — GitHub search API + 本地 1274 issues 快照，无重复；状态：candidate NEW
- 备注：case.cpp 的正面功能三方一致（都支持）；DIFF 仅在属性/签名规格（deleted 复制 / noexcept）层面暴露。

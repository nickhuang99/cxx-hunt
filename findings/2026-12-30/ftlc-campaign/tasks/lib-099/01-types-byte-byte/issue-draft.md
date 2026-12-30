# issue-draft — std::byte

状态：**NOT a new issue** — version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <cstddef>
int main(){ std::byte b{0x7f}; return (int)b == 0x7f ? 0 : 1; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-099/01-types-byte-byte/repro_min.cpp:2:18: error: 'byte' i
- clang cc=1 run=None lib-099/01-types-byte-byte/repro_min.cpp:2:18: error: no type 
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++17 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference types/byte; ISO C++17 [cstddef.syn] (P0298R3)；本实体 since C++17，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。

查重见 `dedup-search.txt`。

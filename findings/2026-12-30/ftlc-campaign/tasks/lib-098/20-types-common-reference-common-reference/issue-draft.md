# issue-draft — std::common_reference

状态：**NOT a new issue** — version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <type_traits>
int main(){ return std::is_same<std::common_reference<int&, int&>::type, int&>::value ? 0 : 1; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-098/20-types-common-reference-common-reference/repro_min.c
- clang cc=1 run=None lib-098/20-types-common-reference-common-reference/repro_min.c
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++20 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference types/common_reference; ISO C++20 [meta.trans.other] (P0551R3/P0898R3)；本实体 since C++20，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。

查重见 `dedup-search.txt`。

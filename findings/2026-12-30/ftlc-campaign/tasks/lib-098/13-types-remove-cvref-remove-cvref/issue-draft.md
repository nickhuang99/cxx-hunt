# issue-draft — std::remove_cvref

状态：**NOT a new issue** — known #1610 (same defect, -std=c++17) + version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <type_traits>
int main(){ return std::is_same<std::remove_cvref<const int&>::type, int>::value ? 0 : 1; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-098/13-types-remove-cvref-remove-cvref/repro_min.cpp:2:38:
- clang cc=1 run=None lib-098/13-types-remove-cvref-remove-cvref/repro_min.cpp:2:38:
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++20 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference types/remove_cvref; ISO C++20 [meta.trans.cv] (P0550R2)；本实体 since C++20，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。已知 #1610 同缺陷（-std=c++17）。

查重见 `dedup-search.txt`。

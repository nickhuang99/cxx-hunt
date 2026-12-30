# issue-draft — std::is_invocable / is_invocable_r / is_nothrow_invocable / is_nothrow_invocable_r

状态：**NOT a new issue** — version-gate family #1365/#1371/#1373/#1413-1416。
版本：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。flags: `-std=c++11 -O0`。

## repro_min.cpp
```cpp
#include <type_traits>
int f(int);
int main(){ return std::is_invocable<decltype(f), int>::value ? 0 : 1; }
```

## 实测（-std=c++11 -O0，三方）
- gcc   cc=1 run=None lib-098/17-types-is-invocable-is-invocableis-invocable-ris-not
- clang cc=1 run=None lib-098/17-types-is-invocable-is-invocableis-invocable-ris-not
- ftlc  cc=0 run=0 

## 版本门证据（-std=c++17 下同一 repro）
- gcc   cc=0 run=0 
- clang cc=0 run=0 
- ftlc  cc=0 run=0 

## 依据
cppreference types/is_invocable; ISO C++17 [meta.rel] (N4502)；本实体 since C++17，在 -std=c++11 下三方规范应拒绝（gcc/clang cc=1），ftlc 接受（cc=0 并运行）。

查重见 `dedup-search.txt`。
